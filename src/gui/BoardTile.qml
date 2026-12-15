import QtQuick

Rectangle {
    id: root

    property int tileX: -1
    property int tileY: -1
    property string terrainType: "Grass"
    property string unitType: ""
    property int ownerColonyId: -1
    property bool highlighted: false

    signal tileClicked(int x, int y)

    readonly property bool isRock: terrainType === "Rock"
    readonly property color terrainColor: isRock ? "#9e9e9e" : "#8fd18b"
    readonly property string picture: unitType === "Worker" ? "🐜" : (isRock ? "🪨" : "")

    color: terrainColor
    radius: 3
    border.color: highlighted ? "#e5a322" : "#628064"
    border.width: highlighted ? 3 : 1

    Rectangle {
        anchors.centerIn: parent
        width: root.width * 0.8
        height: width
        radius: width / 2
        color: root.ownerColonyId === 1 ? "#f5b3a8" : "#a9cdf2"
        visible: root.unitType !== ""
    }

    Text {
        anchors.centerIn: parent
        text: root.picture
        font.pixelSize: 24
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.tileClicked(root.tileX, root.tileY)
    }
}
