import QtQuick

Item {
    id: root

    property var boardModel: null
    property int boardWidth: 10
    property int boardHeight: 8
    property int selectedX: -1
    property int selectedY: -1

    signal tileClicked(int x, int y)

    readonly property real tileSize: Math.min(52, Math.floor(Math.min(width / boardWidth, height / boardHeight)))

    GridView {
        id: grid
        anchors.centerIn: parent
        width: root.boardWidth * root.tileSize
        height: root.boardHeight * root.tileSize
        cellWidth: root.tileSize
        cellHeight: root.tileSize
        interactive: false
        clip: true
        model: root.boardModel

        delegate: BoardTile {
            width: grid.cellWidth
            height: grid.cellHeight
            tileX: model.x
            tileY: model.y
            terrainType: model.terrainType
            unitType: model.unitType
            ownerColonyId: model.ownerColonyId
            highlighted: model.x === root.selectedX && model.y === root.selectedY
            onTileClicked: function(x, y) {
                root.tileClicked(x, y)
            }
        }
    }
}
