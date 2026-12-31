import QtQuick
import QtQuick.Controls

// Compact header button that shows or hides a side pane using the canonical
// shared left/right sidebar symbolic glyph.
HeaderButton {
    id: toggle
    property string side: "left"
    property bool shown: true
    property string paneName: ""
    property string shortcutText: ""
    readonly property string iconName: side === "left" ? "sidebar-show-symbolic" : "sidebar-right-symbolic"
    readonly property color iconTint: !enabled ? "#4a5466"
                                      : shown ? "#ffb454"
                                      : hovered ? "#f4f7fb" : "#8d99aa"
    active: shown
    implicitWidth: 42
    leftPadding: 0
    rightPadding: 0
    contentItem: Item {
        implicitWidth: 18
        implicitHeight: 18
        Image {
            anchors.centerIn: parent
            width: 18
            height: 18
            sourceSize.width: 18
            sourceSize.height: 18
            fillMode: Image.PreserveAspectFit
            smooth: true
            property color tint: toggle.iconTint
            source: "image://icon/" + toggle.iconName + "?r=d"
        }
    }
    ToolTip.visible: hovered
    ToolTip.text: (shown ? "Hide " : "Show ") + paneName
                  + (shortcutText.length > 0 ? " · " + shortcutText : "")
    Accessible.name: (shown ? "Hide " : "Show ") + paneName
}
