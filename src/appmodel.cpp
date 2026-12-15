#include "appmodel.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QStandardPaths>
#include <QUuid>
#include <fcntl.h>
#include <unistd.h>

AppModel::AppModel(QObject *parent)
    : QAbstractListModel(parent)
{
    load();
}

int AppModel::sourceIndex(int filteredIndex) const
{
    if (filteredIndex < 0 || filteredIndex >= m_filtered.size())
        return -1;
    return m_filtered[filteredIndex];
}

bool AppModel::entryLessThan(int a, int b) const
{
    const auto &ea = m_entries[a];
    const auto &eb = m_entries[b];
    int result = 0;
    if (m_sortField == QLatin1String("runtime")) {
        result = static_cast<int>(ea.runtimeType) - static_cast<int>(eb.runtimeType);
        if (result == 0)
            result = ea.name.compare(eb.name, Qt::CaseInsensitive);
    } else if (m_sortField == QLatin1String("date")) {
        result = ea.dateAdded > eb.dateAdded ? 1 : (ea.dateAdded < eb.dateAdded ? -1 : 0);
        if (result == 0)
            result = ea.name.compare(eb.name, Qt::CaseInsensitive);
    } else if (m_sortField == QLatin1String("playtime")) {
        result = ea.playTime < eb.playTime ? -1 : (ea.playTime > eb.playTime ? 1 : 0);
        if (result == 0)
            result = ea.name.compare(eb.name, Qt::CaseInsensitive);
    } else if (m_sortField == QLatin1String("lastplayed")) {
        const bool pa = ea.lastPlayed.isValid();
        const bool pb = eb.lastPlayed.isValid();
        if (pa != pb) {
            // Played entries are always more "recent" than never-played ones.
            result = pa ? 1 : -1;
        } else if (pa) {
            const qint64 la = ea.lastPlayed.toSecsSinceEpoch();
            const qint64 lb = eb.lastPlayed.toSecsSinceEpoch();
            result = la < lb ? -1 : (la > lb ? 1 : 0);
        } else {
            const qint64 da = ea.dateAdded.isValid() ? ea.dateAdded.toSecsSinceEpoch() : Q_INT64_C(-1);
            const qint64 db = eb.dateAdded.isValid() ? eb.dateAdded.toSecsSinceEpoch() : Q_INT64_C(-1);
            result = da < db ? -1 : (da > db ? 1 : 0);
        }
        if (result == 0)
            result = ea.name.compare(eb.name, Qt::CaseInsensitive);
    } else {
        result = ea.name.compare(eb.name, Qt::CaseInsensitive);
    }
    return m_sortAscending ? (result < 0) : (result > 0);
}

static QString runtimeGroup(AppEntry::RuntimeType type)
{
    switch (type) {
    case AppEntry::Proton:
    case AppEntry::Wine:
    case AppEntry::Default:
        return QStringLiteral("windows");
    case AppEntry::Native:
        return QStringLiteral("linux");
    case AppEntry::Retroarch:
        return QStringLiteral("retro");
    case AppEntry::Dosbox:
        return QStringLiteral("dosbox");
    case AppEntry::Uzdoom:
        return QStringLiteral("uzdoom");
    default:
        return {};
    }
}

void AppModel::rebuildFilter()
{
    m_filtered.clear();
    QMap<QString, int> counts;
    for (int i = 0; i < m_entries.size(); ++i) {
        const AppEntry &entry = m_entries[i];
        if (m_showHidden || !entry.hidden) {
            ++counts[QString()];
            const QString group = runtimeGroup(entry.runtimeType);
            if (!group.isEmpty())
                ++counts[group];
        }
        if ((m_showHidden || !entry.hidden) && (m_filter.isEmpty() || entry.name.contains(m_filter, Qt::CaseInsensitive))
            && (m_runtimeFilter.isEmpty() || runtimeGroup(entry.runtimeType) == m_runtimeFilter))
            m_filtered.append(i);
    }
    std::sort(m_filtered.begin(), m_filtered.end(), [this](int a, int b) {
        return entryLessThan(a, b);
    });

    QVariantMap runtimeCounts;
    for (auto it = counts.cbegin(); it != counts.cend(); ++it)
        runtimeCounts.insert(it.key(), it.value());
    if (runtimeCounts != m_runtimeCounts) {
        m_runtimeCounts = runtimeCounts;
        // Queued: rebuildFilter runs inside a model reset, and listeners may reset the model again.
        QMetaObject::invokeMethod(this, &AppModel::runtimeCountsChanged, Qt::QueuedConnection);
    }
}

void AppModel::setShowHidden(bool showHidden)
{
    if (m_showHidden == showHidden)
        return;
    m_showHidden = showHidden;
    beginResetModel();
    rebuildFilter();
    endResetModel();
    Q_EMIT showHiddenChanged();
    Q_EMIT countChanged();
}

void AppModel::setSortField(const QString &field)
{
    if (m_sortField == field)
        return;
    m_sortField = field;
    beginResetModel();
    rebuildFilter();
    endResetModel();
    Q_EMIT sortFieldChanged();
}

void AppModel::setSortAscending(bool ascending)
{
    if (m_sortAscending == ascending)
        return;
    m_sortAscending = ascending;
    beginResetModel();
    rebuildFilter();
    endResetModel();
    Q_EMIT sortAscendingChanged();
}

void AppModel::setFilterString(const QString &filter)
{
    if (m_filter == filter)
        return;
    beginResetModel();
    m_filter = filter;
    rebuildFilter();
    endResetModel();
    Q_EMIT countChanged();
}

void AppModel::setRuntimeFilter(const QString &group)
{
    if (m_runtimeFilter == group)
        return;
    beginResetModel();
    m_runtimeFilter = group;
    rebuildFilter();
    endResetModel();
    Q_EMIT countChanged();
}

int AppModel::rowCount(const QModelIndex &) const
{
    return m_filtered.size();
}

QVariant AppModel::data(const QModelIndex &index, int role) const
{
    int src = sourceIndex(index.row());
    if (src < 0)
        return {};

    const auto &e = m_entries[src];
    switch (role) {
    case IdRole:
        return e.id;
    case NameRole:
        return e.name;
    case ExePathRole:
        return e.exePath;
    case RuntimeTypeRole:
        return QString::fromLatin1(AppEntry::runtimeTypeString(e.runtimeType));
    case ProtonPathRole:
        return e.protonPath;
    case ProtonPrefixRole:
        return e.protonPrefix;
    case WineBinaryRole:
        return e.wineBinary;
    case WinePrefixRole:
        return e.winePrefix;
    case IconPathRole:
        return e.iconPath;
    case GridPathRole:
        return e.gridPath;
    case HeroPathRole:
        return e.heroPath;
    case LogoPathRole:
        return e.logoPath;
    case SteamGridDbIdRole:
        return e.steamGridDbId;
    case SteamAppIdRole:
        return e.steamAppId;
    case PlatformSlugRole:
        return e.platformSlug;
    case CustomCorePathRole:
        return e.customCorePath;
    case UzdoomPathRole:
        return e.uzdoomPath;
    case DosboxPathRole:
        return e.dosboxPath;
    case UzdoomModsRole:
        return e.uzdoomMods;
    case DosboxImagesRole:
        return e.dosboxImages;
    case LaunchOptionsRole:
        return e.launchOptions;
    case EnableLoggingRole:
        return e.enableLogging;
    case HiddenRole:
        return e.hidden;
    case PlayTimeRole:
        return e.playTime;
    case ProtonGameIdRole:
        return e.protonGameId;
    case EnableMangohudRole:
        return e.enableMangohud;
    case EnableGamemodeRole:
        return e.enableGamemode;
    case EnablePreferSdlRole:
        return e.enablePreferSdl;
    case EnableNsenterRole:
        return e.enableNsenter;
    case GpuRole:
        return e.gpu;
    case EnvVarsRole:
        return e.envVars;
    case LastPlayedRole:
        return e.lastPlayed;
    case EnableAutoHdrRole:
        return e.enableAutoHdr;
    }
    return {};
}

QHash<int, QByteArray> AppModel::roleNames() const
{
    return {
        {IdRole, "appId"},
        {NameRole, "name"},
        {ExePathRole, "exePath"},
        {RuntimeTypeRole, "runtimeType"},
        {ProtonPathRole, "protonPath"},
        {ProtonPrefixRole, "protonPrefix"},
        {WineBinaryRole, "wineBinary"},
        {WinePrefixRole, "winePrefix"},
        {IconPathRole, "iconPath"},
        {GridPathRole, "gridPath"},
        {HeroPathRole, "heroPath"},
        {LogoPathRole, "logoPath"},
        {SteamGridDbIdRole, "steamGridDbId"},
        {SteamAppIdRole, "steamAppId"},
        {PlatformSlugRole, "platformSlug"},
        {CustomCorePathRole, "customCorePath"},
        {UzdoomPathRole, "uzdoomPath"},
        {DosboxPathRole, "dosboxPath"},
        {UzdoomModsRole, "uzdoomMods"},
        {DosboxImagesRole, "dosboxImages"},
        {LaunchOptionsRole, "launchOptions"},
        {EnableLoggingRole, "enableLogging"},
        {HiddenRole, "hidden"},
        {PlayTimeRole, "playTime"},
        {ProtonGameIdRole, "protonGameId"},
        {EnableMangohudRole, "enableMangohud"},
        {EnableGamemodeRole, "enableGamemode"},
        {EnablePreferSdlRole, "enablePreferSdl"},
        {EnableNsenterRole, "enableNsenter"},
        {GpuRole, "gpu"},
        {EnvVarsRole, "envVars"},
        {LastPlayedRole, "lastPlayed"},
        {EnableAutoHdrRole, "enableAutoHdr"},
    };
}

QString AppModel::addApp(const QVariantMap &app)
{
    AppEntry e;
    e.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    e.updateFromVariantMap(app);
    if (!e.dateAdded.isValid())
        e.dateAdded = QDateTime::currentDateTime();

    beginResetModel();
    m_entries.append(e);
    rebuildFilter();
    endResetModel();
    Q_EMIT countChanged();
    save();
    return e.id;
}

void AppModel::duplicateApp(const QString &id, const QString &newName)
{
    for (const AppEntry &source : std::as_const(m_entries)) {
        if (source.id != id)
            continue;

        // Same settings, prefix, artwork and play history, as a new entry.
        AppEntry copy = source;
        copy.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        copy.name = newName;
        copy.dateAdded = QDateTime::currentDateTime();

        beginResetModel();
        m_entries.append(copy);
        rebuildFilter();
        endResetModel();
        Q_EMIT countChanged();
        save();
        return;
    }
}

void AppModel::removeApp(int index)
{
    int src = sourceIndex(index);
    if (src < 0)
        return;

    beginResetModel();
    m_entries.removeAt(src);
    rebuildFilter();
    endResetModel();
    Q_EMIT countChanged();
    save();
}

void AppModel::removeAndCleanApp(int index)
{
    int src = sourceIndex(index);
    if (src < 0)
        return;

    if (!m_entries[src].winePrefix.isEmpty()) {
        if (QDir(m_entries[src].winePrefix).exists()) {
            QDir(m_entries[src].winePrefix).removeRecursively();
        }
    }

    if (!m_entries[src].protonPrefix.isEmpty()) {
        if (QDir(m_entries[src].protonPrefix).exists()) {
            QDir(m_entries[src].protonPrefix).removeRecursively();
        }
    }

    AppModel::removeApp(index);
}

void AppModel::editApp(int index, const QVariantMap &app)
{
    int src = sourceIndex(index);
    if (src < 0)
        return;

    auto &e = m_entries[src];
    e.updateFromVariantMap(app);

    beginResetModel();
    rebuildFilter();
    endResetModel();
    Q_EMIT countChanged();
    save();
}

void AppModel::editAppById(const QString &id, const QVariantMap &app)
{
    // Identifies the entry by its stable id rather than a grid position, since
    // the grid can reorder (e.g. a running game's lastPlayed updating) while an
    // edit dialog referencing a positional index is still open.
    for (int i = 0; i < m_entries.size(); ++i) {
        if (m_entries[i].id != id)
            continue;

        m_entries[i].updateFromVariantMap(app);

        beginResetModel();
        rebuildFilter();
        endResetModel();
        Q_EMIT countChanged();
        save();
        return;
    }
}

void AppModel::setHidden(const QString &id, bool hidden)
{
    for (int src = 0; src < m_entries.size(); ++src) {
        if (m_entries[src].id != id)
            continue;
        if (m_entries[src].hidden == hidden)
            return;

        m_entries[src].hidden = hidden;
        const int row = m_filtered.indexOf(src);
        if (row >= 0) {
            if (m_showHidden) {
                const QModelIndex idx = index(row);
                Q_EMIT dataChanged(idx, idx, {HiddenRole});
            } else {
                beginRemoveRows(QModelIndex(), row, row);
                m_filtered.removeAt(row);
                endRemoveRows();
                Q_EMIT countChanged();
            }
        }
        save();
        return;
    }
}

void AppModel::updateAppArt(const QString &id,
                            const QString &iconPath,
                            const QString &gridPath,
                            const QString &heroPath,
                            const QString &logoPath,
                            int steamGridDbId)
{
    for (int i = 0; i < m_entries.size(); ++i) {
        if (m_entries[i].id == id) {
            if (!iconPath.isEmpty())
                m_entries[i].iconPath = iconPath;
            if (!gridPath.isEmpty())
                m_entries[i].gridPath = gridPath;
            if (!heroPath.isEmpty())
                m_entries[i].heroPath = heroPath;
            if (!logoPath.isEmpty())
                m_entries[i].logoPath = logoPath;
            if (steamGridDbId > 0)
                m_entries[i].steamGridDbId = steamGridDbId;
            beginResetModel();
            rebuildFilter();
            endResetModel();
            save();
            return;
        }
    }
}

void AppModel::addPlayTime(const QString &key, qint64 seconds)
{
    for (int i = 0; i < m_entries.size(); ++i) {
        if (m_entries[i].id != key && m_entries[i].exePath != key)
            continue;
        m_entries[i].playTime += seconds;
        m_entries[i].lastPlayed = QDateTime::currentDateTime();

        if (m_sortField == QLatin1String("lastplayed")) {
            QVector<int> resorted = m_filtered;
            std::sort(resorted.begin(), resorted.end(), [this](int a, int b) {
                return entryLessThan(a, b);
            });
            if (resorted != m_filtered) {
                beginResetModel();
                m_filtered = resorted;
                endResetModel();
            } else {
                for (int f = 0; f < m_filtered.size(); ++f) {
                    if (m_filtered[f] == i) {
                        QModelIndex idx = index(f, 0);
                        Q_EMIT dataChanged(idx, idx, {PlayTimeRole, LastPlayedRole});
                        break;
                    }
                }
            }
        } else {
            for (int f = 0; f < m_filtered.size(); ++f) {
                if (m_filtered[f] == i) {
                    QModelIndex idx = index(f, 0);
                    Q_EMIT dataChanged(idx, idx, {PlayTimeRole, LastPlayedRole});
                    break;
                }
            }
        }
        // Throttle disk writes: flush at most every 10 seconds while a game runs.
        if (++m_saveCounter >= 10) {
            m_saveCounter = 0;
            save();
        }
        return;
    }
}

QVariantMap AppModel::getApp(int index) const
{
    int src = sourceIndex(index);
    if (src < 0)
        return {};

    const auto &e = m_entries[src];
    return e.toVariantMap();
}

QString AppModel::configPath() const
{
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(dir);
    return dir + QStringLiteral("/apps.json");
}

QVariantMap AppModel::getAppById(const QString &id) const
{
    for (const auto &e : m_entries) {
        if (e.id == id) {
            return e.toVariantMap();
        }
    }
    return {};
}

QVariantMap AppModel::getAppByExePath(const QString &exePath) const
{
    for (int i = 0; i < m_entries.size(); ++i) {
        if (m_entries[i].exePath == exePath) {
            return m_entries[i].toVariantMap();
        }
    }
    return {};
}

QString AppModel::generateUUID() const
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

bool AppModel::hasSteamApp(int appId) const
{
    for (const auto &e : m_entries) {
        if (e.steamAppId == appId && e.steamAppId > 0)
            return true;
    }
    return false;
}

void AppModel::load()
{
    QString path = configPath();
    QByteArray raw;
    QFile f(path);
    if (f.open(QIODevice::ReadOnly))
        raw = f.readAll();

    // Recover from a previous version's non-atomic save(): if apps.json is
    // missing/empty but a leftover .tmp exists and parses, that's the real
    // data - a crash/power loss landed between removing the old file and
    // renaming the new one into place.
    bool recoveredFromTmp = false;
    if (raw.trimmed().isEmpty() || !QJsonDocument::fromJson(raw).isArray()) {
        QFile tmp(path + QStringLiteral(".tmp"));
        if (tmp.open(QIODevice::ReadOnly)) {
            QByteArray tmpRaw = tmp.readAll();
            if (QJsonDocument::fromJson(tmpRaw).isArray()) {
                raw = tmpRaw;
                recoveredFromTmp = true;
            }
        }
    }

    auto doc = QJsonDocument::fromJson(raw);
    if (!doc.isArray())
        return;

    bool needsMigration = false;
    beginResetModel();
    m_entries.clear();
    for (const auto &val : doc.array()) {
        auto obj = val.toObject();
        if (!obj.contains(QStringLiteral("id")))
            needsMigration = true;
        m_entries.append(AppEntry::fromJson(obj));
    }
    rebuildFilter();
    endResetModel();
    Q_EMIT countChanged();

    if (needsMigration || recoveredFromTmp)
        save();
}

static QJsonValue rebaseJson(const QJsonValue &value, const QString &oldRoot, const QString &newRoot)
{
    if (value.isString()) {
        const QString s = value.toString();
        if (s == oldRoot)
            return newRoot;
        if (s.startsWith(oldRoot + QLatin1Char('/')))
            return QString(newRoot + s.mid(oldRoot.size()));
        return value;
    }
    if (value.isArray()) {
        QJsonArray arr = value.toArray();
        for (int i = 0; i < arr.size(); ++i)
            arr[i] = rebaseJson(arr[i], oldRoot, newRoot);
        return arr;
    }
    if (value.isObject()) {
        QJsonObject obj = value.toObject();
        for (auto it = obj.begin(); it != obj.end(); ++it)
            it.value() = rebaseJson(it.value(), oldRoot, newRoot);
        return obj;
    }
    return value;
}

void AppModel::rewritePaths(const QString &oldRoot, const QString &newRoot)
{
    beginResetModel();
    for (AppEntry &entry : m_entries)
        entry = AppEntry::fromJson(rebaseJson(entry.toJson(), oldRoot, newRoot).toObject());
    rebuildFilter();
    endResetModel();
    save();
}

void AppModel::save() const
{
    QJsonArray arr;
    for (const auto &e : m_entries)
        arr.append(e.toJson());
    const QByteArray data = QJsonDocument(arr).toJson();

    const QString path = configPath();
    const QString tmpPath = path + QStringLiteral(".tmp");

    QFile f(tmpPath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return;
    if (f.write(data) != data.size()) {
        f.close();
        return;
    }

    f.flush();
    fsync(f.handle());
    f.close();

    // POSIX rename() atomically replaces an existing destination in one
    // syscall - unlike QFile::rename(), which refuses to overwrite.
    const QByteArray tmpPathEnc = QFile::encodeName(tmpPath);
    const QByteArray pathEnc = QFile::encodeName(path);
    if (::rename(tmpPathEnc.constData(), pathEnc.constData()) != 0)
        return;

    // fsync the directory too, so the rename itself survives a power loss
    QByteArray dirEnc = QFile::encodeName(QFileInfo(path).absolutePath());
    int dirFd = ::open(dirEnc.constData(), O_RDONLY);
    if (dirFd >= 0) {
        ::fsync(dirFd);
        ::close(dirFd);
    }
}
