import QtQuick
import QtQuick.Controls

Page {
    id: root

    property bool canContinue: false

    signal newGameRequested()
    signal continueRequested()
    signal rulesRequested()
    signal quitRequested()

    background: Rectangle {
        color: "#f1f4ed"
    }

    Column {
        anchors.centerIn: parent
        width: 360
        spacing: 16

        Label {
            width: parent.width
            text: "Válka mravenišť"
            color: "#29452d"
            font.pixelSize: 34
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
        }

        Label {
            width: parent.width
            text: "Tahová strategie"
            color: "#526658"
            font.pixelSize: 16
            horizontalAlignment: Text.AlignHCenter
        }

        Item {
            width: parent.width
            height: 16
        }

        GameButton {
            width: parent.width
            height: 48
            font.pixelSize: 16
            text: "Nová hra"
            onClicked: root.newGameRequested()
        }

        GameButton {
            width: parent.width
            height: 48
            font.pixelSize: 16
            text: "Pokračovat"
            visible: root.canContinue
            onClicked: root.continueRequested()
        }

        GameButton {
            width: parent.width
            height: 48
            font.pixelSize: 16
            text: "Pravidla"
            onClicked: root.rulesRequested()
        }

        GameButton {
            width: parent.width
            height: 48
            font.pixelSize: 16
            text: "Ukončit"
            textColor: "#7a2a2a"
            onClicked: root.quitRequested()
        }
    }
}
