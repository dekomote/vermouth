import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Window
import QtCore
import org.kde.kirigami as Kirigami

GridView {
    id: gridView

    property real scaleFactor: 1.0
    property bool wheelZoomEnabled: false
    property string viewType: "grid"
    property bool showNames: true
    property bool showPlayTime: true
    property bool active: true
    property bool showHidden: true
    readonly property bool showScrollBar: settingsManager.showScrollBar
    readonly property bool scrollBarVisible: showScrollBar && contentHeight + topMargin + bottomMargin > height
    property string sortField: "name"
    property bool sortAscending: true
    topMargin: Kirigami.Units.mediumSpacing
    bottomMargin: Kirigami.Units.mediumSpacing
    leftMargin: Kirigami.Units.mediumSpacing
    rightMargin: Kirigami.Units.mediumSpacing + (scrollBarVisible ? vScrollBar.implicitWidth : 0)

    Settings {
        id: viewSettings
        category: "GridView"
        property alias scaleFactor: gridView.scaleFactor
        property alias viewType: gridView.viewType
        property alias showNames: gridView.showNames
        property alias showPlayTime: gridView.showPlayTime
        property alias showHidden: gridView.showHidden
        property alias sortField: gridView.sortField
        property alias sortAscending: gridView.sortAscending
    }

    cellWidth: {
        var base = viewType === "hero" ? 306 : viewType === "grid" ? 200 : 140;
        base *= scaleFactor;
        if (width <= 0 || count <= 0)
            return base;
        var trueWidth = (width - leftMargin - rightMargin);
        var cols = Math.max(1, Math.floor(trueWidth / base));
        if (count <= cols)
            return Math.floor(Math.min(trueWidth / count, base));
        return Math.floor(Math.max(base, trueWidth / cols));
    }
    cellHeight: {
        var baseH = viewType === "hero" ? 143 : viewType === "grid" ? 300 : (showNames ? 140 : 120);
        baseH *= scaleFactor;
        var baseW = viewType === "hero" ? 306 : viewType === "grid" ? 200 : 140;
        baseW *= scaleFactor;
        return Math.floor(cellWidth * (baseH / baseW));
    }

    clip: true
    focus: true
    keyNavigationEnabled: true

    QQC2.ScrollBar.vertical: QQC2.ScrollBar {
        id: vScrollBar
        policy: gridView.showScrollBar ? QQC2.ScrollBar.AsNeeded : QQC2.ScrollBar.AlwaysOff
    }

    property int zoomDelta: 0

    Kirigami.WheelHandler {
        target: gridView
        filterMouseEvents: true
        onWheel: event => {
            if (!gridView.wheelZoomEnabled || !(event.modifiers & Qt.ControlModifier))
                return;
            event.accepted = true;
            gridView.zoomDelta += event.angleDelta.y !== 0 ? event.angleDelta.y : event.pixelDelta.y;
            const steps = Math.trunc(gridView.zoomDelta / 120);
            gridView.zoomDelta -= steps * 120;
            if (steps !== 0)
                gridView.scaleFactor = Math.max(0.8, Math.min(1.8, gridView.scaleFactor + steps * 0.2));
        }
    }

    property int savedIndex: -1

    onActiveFocusChanged: {
        // Keep the selection when the whole window loses focus (e.g. a game takes over).
        if (!activeFocus && Window.active) {
            savedIndex = currentIndex;
            currentIndex = -1;
        } else if (activeFocus && currentIndex < 0 && savedIndex >= 0) {
            currentIndex = Math.min(savedIndex, count - 1);
        }
    }

    TapHandler {
        onTapped: {
            gridView.currentIndex = -1;
        }
    }
}
