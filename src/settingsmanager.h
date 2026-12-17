#pragma once

#include <QObject>
#include <QSettings>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>

class SettingsManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString defaultPrefixDir READ defaultPrefixDir WRITE setDefaultPrefixDir NOTIFY defaultPrefixDirChanged)
    Q_PROPERTY(QString assetsDir READ assetsDir WRITE setAssetsDir NOTIFY storageDirsChanged)
    Q_PROPERTY(QString localProtonDir READ localProtonDir WRITE setLocalProtonDir NOTIFY storageDirsChanged)
    Q_PROPERTY(QString localWineDir READ localWineDir WRITE setLocalWineDir NOTIFY storageDirsChanged)
    Q_PROPERTY(QString defaultGamePrefix READ defaultGamePrefix WRITE setDefaultGamePrefix NOTIFY defaultGamePrefixChanged)
    Q_PROPERTY(QString defaultWinePrefix READ defaultWinePrefix WRITE setDefaultWinePrefix NOTIFY defaultWinePrefixChanged)
    Q_PROPERTY(QString gamepadFullscreenButton READ gamepadFullscreenButton WRITE setGamepadFullscreenButton NOTIFY gamepadFullscreenButtonChanged)
    Q_PROPERTY(QStringList extraProtonPaths READ extraProtonPaths WRITE setExtraProtonPaths NOTIFY extraProtonPathsChanged)
    Q_PROPERTY(QString defaultRuntimeType READ defaultRuntimeType WRITE setDefaultRuntimeType NOTIFY defaultRuntimeChanged)
    Q_PROPERTY(QString defaultProtonPath READ defaultProtonPath WRITE setDefaultProtonPath NOTIFY defaultRuntimeChanged)
    Q_PROPERTY(QString defaultWineBinary READ defaultWineBinary WRITE setDefaultWineBinary NOTIFY defaultRuntimeChanged)
    Q_PROPERTY(bool drawerPinned READ drawerPinned WRITE setDrawerPinned NOTIFY drawerPinnedChanged)
    Q_PROPERTY(QString umuPath READ umuPath WRITE setUmuPath NOTIFY umuPathChanged)
    Q_PROPERTY(QStringList globalEnvVars READ globalEnvVars WRITE setGlobalEnvVars NOTIFY globalEnvVarsChanged)
    Q_PROPERTY(QVariantList envPresets READ envPresets NOTIFY envPresetsChanged)
    Q_PROPERTY(QVariantMap globalLaunchOptions READ globalLaunchOptions NOTIFY globalLaunchOptionsChanged)
    Q_PROPERTY(QString defaultGpu READ defaultGpu WRITE setDefaultGpu NOTIFY defaultGpuChanged)
    Q_PROPERTY(bool bigPicture READ bigPicture WRITE setBigPicture NOTIFY bigPictureChanged)
    Q_PROPERTY(bool lightsOut READ lightsOut WRITE setLightsOut NOTIFY lightsOutChanged)
    Q_PROPERTY(QString themeId READ themeId WRITE setThemeId NOTIFY themeIdChanged)
    Q_PROPERTY(QString bigScreenThemeId READ bigScreenThemeId WRITE setBigScreenThemeId NOTIFY bigScreenThemeIdChanged)
    Q_PROPERTY(QString steamGridDbApiKey READ steamGridDbApiKey WRITE setSteamGridDbApiKey NOTIFY steamGridDbApiKeyChanged)
    Q_PROPERTY(bool autoDownloadArt READ autoDownloadArt WRITE setAutoDownloadArt NOTIFY autoDownloadArtChanged)
    Q_PROPERTY(QString rommServerUrl READ rommServerUrl WRITE setRommServerUrl NOTIFY rommServerUrlChanged)
    Q_PROPERTY(QString rommApiKey READ rommApiKey WRITE setRommApiKey NOTIFY rommApiKeyChanged)
    Q_PROPERTY(QString gogRefreshToken READ gogRefreshToken WRITE setGogRefreshToken NOTIFY gogRefreshTokenChanged)
    Q_PROPERTY(QString gogUsername READ gogUsername WRITE setGogUsername NOTIFY gogUsernameChanged)
    Q_PROPERTY(bool gogEnabled READ gogEnabled WRITE setGogEnabled NOTIFY gogEnabledChanged)
    Q_PROPERTY(QString gogCacheDir READ gogCacheDir WRITE setGogCacheDir NOTIFY gogCacheDirChanged)
    Q_PROPERTY(QString gogInstallDir READ gogInstallDir WRITE setGogInstallDir NOTIFY gogInstallDirChanged)
    Q_PROPERTY(QString retroarchPath READ retroarchPath WRITE setRetroarchPath NOTIFY retroarchPathChanged)
    Q_PROPERTY(QString uzdoomPath READ uzdoomPath WRITE setUzdoomPath NOTIFY uzdoomPathChanged)
    Q_PROPERTY(QString dosboxPath READ dosboxPath WRITE setDosboxPath NOTIFY dosboxPathChanged)
    Q_PROPERTY(QString romCacheDir READ romCacheDir WRITE setRomCacheDir NOTIFY romCacheDirChanged)
    Q_PROPERTY(bool firstRunComplete READ firstRunComplete WRITE setFirstRunComplete NOTIFY firstRunCompleteChanged)
    Q_PROPERTY(bool showTips READ showTips WRITE setShowTips NOTIFY showTipsChanged)
    Q_PROPERTY(bool sleepInhibited READ sleepInhibited WRITE setSleepInhibited NOTIFY sleepInhibitedChanged)
    Q_PROPERTY(bool gridAltBackground READ gridAltBackground WRITE setGridAltBackground NOTIFY gridAltBackgroundChanged)
    Q_PROPERTY(bool showScrollBar READ showScrollBar WRITE setShowScrollBar NOTIFY showScrollBarChanged)
    Q_PROPERTY(bool showRunnerIcons READ showRunnerIcons WRITE setShowRunnerIcons NOTIFY showRunnerIconsChanged)
    Q_PROPERTY(bool steamShortcutsEnabled READ steamShortcutsEnabled WRITE setSteamShortcutsEnabled NOTIFY steamShortcutsEnabledChanged)
    Q_PROPERTY(bool defaultMangohud READ defaultMangohud WRITE setDefaultMangohud NOTIFY defaultMangohudChanged)
    Q_PROPERTY(bool defaultGamemode READ defaultGamemode WRITE setDefaultGamemode NOTIFY defaultGamemodeChanged)

public:
    explicit SettingsManager(QObject *parent = nullptr);

    QString defaultPrefixDir() const;
    Q_INVOKABLE void setDefaultPrefixDir(const QString &path);

    // Folders for downloaded runtimes and game art; empty means the default under the app data directory.
    // Trims whitespace and trailing slashes; empty stays empty.
    Q_INVOKABLE static QString cleanDir(const QString &path);
    QString filePath() const
    {
        return m_settings.fileName();
    }
    void sync()
    {
        m_settings.sync();
    }
    QString assetsDir() const;
    Q_INVOKABLE void setAssetsDir(const QString &path);
    QString localProtonDir() const;
    Q_INVOKABLE void setLocalProtonDir(const QString &path);
    QString localWineDir() const;
    Q_INVOKABLE void setLocalWineDir(const QString &path);
    // Points every saved setting under oldRoot at newRoot.
    void rewritePaths(const QString &oldRoot, const QString &newRoot);

    QString defaultGamePrefix() const;
    Q_INVOKABLE void setDefaultGamePrefix(const QString &path);

    QString defaultWinePrefix() const;
    Q_INVOKABLE void setDefaultWinePrefix(const QString &path);

    QString gamepadFullscreenButton() const;
    Q_INVOKABLE void setGamepadFullscreenButton(const QString &button);

    QStringList skippedUpdates() const;
    void skipUpdate(const QString &key);

    QStringList extraProtonPaths() const;
    void setExtraProtonPaths(const QStringList &paths);

    Q_INVOKABLE void addExtraProtonPath(const QString &path);
    Q_INVOKABLE void removeExtraProtonPath(int index);

    QString defaultRuntimeType() const;
    Q_INVOKABLE void setDefaultRuntimeType(const QString &type);

    QString defaultProtonPath() const;
    Q_INVOKABLE void setDefaultProtonPath(const QString &path);

    QString defaultWineBinary() const;
    Q_INVOKABLE void setDefaultWineBinary(const QString &path);

    bool drawerPinned() const;
    Q_INVOKABLE void setDrawerPinned(bool pinned);

    QString umuPath() const;
    Q_INVOKABLE void setUmuPath(const QString &path);
    // True for the umu-run Vermouth downloaded (<some folder>/umu/umu-run), as opposed to one the user picked.
    static bool isDownloadedUmu(const QString &path);

    QStringList globalEnvVars() const;
    Q_INVOKABLE void setGlobalEnvVars(const QStringList &vars);

    // Named groups of env vars, each {name, description, vars: ["KEY=value", ...]}. Seeded with defaults until the user saves their own.
    QVariantList envPresets() const;
    Q_INVOKABLE void setEnvPresets(const QVariantList &presets);
    Q_INVOKABLE QVariantList defaultEnvPresets() const;

    // Launch options applied to every game of a runtime type (proton, wine, native, uzdoom, dosbox, steam) unless the game sets its own.
    QVariantMap globalLaunchOptions() const;
    Q_INVOKABLE void setGlobalLaunchOption(const QString &runtimeType, const QString &options);

    // PCI slot of the GPU games run on by default, empty for the system default.
    QString defaultGpu() const;
    Q_INVOKABLE void setDefaultGpu(const QString &gpu);

    bool bigPicture() const;
    Q_INVOKABLE void setBigPicture(bool enabled);

    bool lightsOut() const;
    Q_INVOKABLE void setLightsOut(bool enabled);

    QString themeId() const;
    Q_INVOKABLE void setThemeId(const QString &id);

    QString bigScreenThemeId() const;
    Q_INVOKABLE void setBigScreenThemeId(const QString &id);

    QString steamGridDbApiKey() const;
    Q_INVOKABLE void setSteamGridDbApiKey(const QString &key);

    bool autoDownloadArt() const;
    Q_INVOKABLE void setAutoDownloadArt(bool enabled);

    QString rommServerUrl() const;
    Q_INVOKABLE void setRommServerUrl(const QString &url);
    QString rommApiKey() const;
    Q_INVOKABLE void setRommApiKey(const QString &key);
    QString retroarchPath() const;
    Q_INVOKABLE void setRetroarchPath(const QString &path);
    QString uzdoomPath() const;
    Q_INVOKABLE void setUzdoomPath(const QString &path);
    QString dosboxPath() const;
    Q_INVOKABLE void setDosboxPath(const QString &path);
    QString romCacheDir() const;
    Q_INVOKABLE void setRomCacheDir(const QString &dir);

    QString gogRefreshToken() const;
    Q_INVOKABLE void setGogRefreshToken(const QString &token);
    QString gogUsername() const;
    Q_INVOKABLE void setGogUsername(const QString &name);
    bool gogEnabled() const;
    Q_INVOKABLE void setGogEnabled(bool enabled);

    QString gogCacheDir() const;
    Q_INVOKABLE void setGogCacheDir(const QString &dir);
    QString gogInstallDir() const;
    Q_INVOKABLE void setGogInstallDir(const QString &dir);

    QVariantMap gogInstalledGames() const;
    Q_INVOKABLE void setGogInstalledGame(const QString &gameId, const QString &exePath);
    Q_INVOKABLE void removeGogInstalledGame(const QString &gameId);

    bool firstRunComplete() const;
    Q_INVOKABLE void setFirstRunComplete(bool complete);

    bool showTips() const;
    Q_INVOKABLE void setShowTips(bool enabled);

    bool sleepInhibited() const;
    Q_INVOKABLE void setSleepInhibited(bool inhibited);

    bool gridAltBackground() const;
    Q_INVOKABLE void setGridAltBackground(bool enabled);
    bool showScrollBar() const;
    Q_INVOKABLE void setShowScrollBar(bool enabled);

    bool showRunnerIcons() const;
    Q_INVOKABLE void setShowRunnerIcons(bool enabled);

    bool steamShortcutsEnabled() const;
    Q_INVOKABLE void setSteamShortcutsEnabled(bool enabled);

    // Pre-checked state of the MangoHud and GameMode checkboxes when adding a new game.
    bool defaultMangohud() const;
    Q_INVOKABLE void setDefaultMangohud(bool enabled);

    bool defaultGamemode() const;
    Q_INVOKABLE void setDefaultGamemode(bool enabled);

    QVariantMap rommCoreMap() const;
    Q_INVOKABLE QString rommCore(const QString &platformSlug) const;
    Q_INVOKABLE void setRommCore(const QString &platformSlug, const QString &corePath);

    QVariantMap rommGameCoreMap() const;
    Q_INVOKABLE QString rommGameCore(int romId) const;
    Q_INVOKABLE void setRommGameCore(int romId, const QString &corePath);

Q_SIGNALS:
    void defaultPrefixDirChanged();
    void storageDirsChanged();
    void defaultGamePrefixChanged();
    void defaultWinePrefixChanged();
    void gamepadFullscreenButtonChanged();
    void extraProtonPathsChanged();
    void defaultRuntimeChanged();
    void drawerPinnedChanged();
    void umuPathChanged();
    void globalEnvVarsChanged();
    void envPresetsChanged();
    void globalLaunchOptionsChanged();
    void defaultGpuChanged();
    void bigPictureChanged();
    void lightsOutChanged();
    void themeIdChanged();
    void bigScreenThemeIdChanged();
    void steamGridDbApiKeyChanged();
    void autoDownloadArtChanged();
    void rommServerUrlChanged();
    void rommApiKeyChanged();
    void gogRefreshTokenChanged();
    void gogUsernameChanged();
    void gogEnabledChanged();
    void gogCacheDirChanged();
    void gogInstallDirChanged();
    void gogInstalledGamesChanged();
    void retroarchPathChanged();
    void uzdoomPathChanged();
    void dosboxPathChanged();
    void romCacheDirChanged();
    void firstRunCompleteChanged();
    void showTipsChanged();
    void sleepInhibitedChanged();
    void gridAltBackgroundChanged();
    void showScrollBarChanged();
    void showRunnerIconsChanged();
    void steamShortcutsEnabledChanged();
    void defaultMangohudChanged();
    void defaultGamemodeChanged();
    void rommCoreMapChanged();
    void rommGameCoreMapChanged();

private:
    QSettings m_settings;
    bool m_lightsOut = false; // intentionally not persisted - always starts off
};
