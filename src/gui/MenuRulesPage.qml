import QtQuick
import QtQuick.Controls

Page {
    id: root

    signal backRequested()

    background: Rectangle {
        color: "#f1f4ed"
    }

    ScrollView {
        anchors.fill: parent
        contentWidth: availableWidth

        Column {
            anchors.horizontalCenter: parent.horizontalCenter
            width: root.width - 40
            spacing: 14

            Item {
                width: parent.width
                height: 20
            }

            Label {
                text: "Pravidla hry"
                font.pixelSize: 26
                font.bold: true
                color: "#29452d"
            }

            Label {
                width: parent.width
                text: "Dvě mravenčí kolonie soupeří o území zahrady."
                color: "#2b3d2d"
                font.pixelSize: 15
                wrapMode: Text.WordWrap
            }

            Label {
                width: parent.width
                text: "Jednotky se pohybují po mapě. Tráva stojí 1 bod pohybu, kámen 2 body a dává +1 k obraně."
                color: "#2b3d2d"
                font.pixelSize: 15
                wrapMode: Text.WordWrap
            }

            Label {
                width: parent.width
                text: "Dělnice (D / d) mají 2 akční body za tah, každý přesun stojí jeden."
                color: "#2b3d2d"
                font.pixelSize: 15
                wrapMode: Text.WordWrap
            }

            Label {
                width: parent.width
                text: "Hráči se střídají tlačítkem Konec tahu."
                color: "#2b3d2d"
                font.pixelSize: 15
                wrapMode: Text.WordWrap
            }

            Label {
                width: parent.width
                text: "Cílem hry je ovládnout zahradu a zničit nepřátelské kolonie."
                color: "#2b3d2d"
                font.pixelSize: 15
                wrapMode: Text.WordWrap
            }

            Item {
                width: parent.width
                height: 12
            }

            GameButton {
                height: 42
                text: "Zpět do menu"
                onClicked: root.backRequested()
            }

            Item {
                width: parent.width
                height: 20
            }
        }
    }
}
