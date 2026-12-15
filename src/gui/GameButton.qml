import QtQuick
import QtQuick.Controls

Button {
    id: root

    property color textColor: "#29452d"

    font.pixelSize: 14

    contentItem: Text {
        text: root.text
        font.pixelSize: root.font.pixelSize
        font.bold: true
        color: root.textColor
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    background: Rectangle {
        implicitWidth: 120
        color: root.down ? "#d0dbc5" : (root.hovered ? "#e0ebd8" : "#ffffff")
        border.color: "#8fa391"
        border.width: 1
        radius: 6
    }
}
