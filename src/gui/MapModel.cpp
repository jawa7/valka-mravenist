#include "MapModel.h"

#include <QString>
#include "GameBoard.h"
#include "Terrain.h"
#include "Unit.h"

MapModel::MapModel(const GameBoard& board, QObject* parent)
    : QAbstractListModel(parent), m_board(board)
{
}

int MapModel::boardWidth() const
{
    return m_board.getWidth();
}

int MapModel::boardHeight() const
{
    return m_board.getHeight();
}

int MapModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_board.getTileCount();
}

QVariant MapModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) {
        return QVariant();
    }

    int x = index.row() % boardWidth();
    int y = index.row() / boardWidth();
    const Tile* tile = m_board.getTile(x, y);

    switch (role) {
    case XRole:
        return x;
    case YRole:
        return y;
    case TerrainTypeRole:
        if (tile->getTerrain().getType() == TerrainType::Rock) {
            return QStringLiteral("Rock");
        }
        return QStringLiteral("Grass");
    case UnitTypeRole:
        if (tile->getUnit() && tile->getUnit()->getType() == UnitType::Worker) {
            return QStringLiteral("Worker");
        }
        return QString();
    case OwnerColonyIdRole:
        if (tile->getUnit()) {
            return tile->getUnit()->getOwnerColonyId();
        }
        return -1;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> MapModel::roleNames() const
{
    return {
        {XRole, "x"},
        {YRole, "y"},
        {TerrainTypeRole, "terrainType"},
        {UnitTypeRole, "unitType"},
        {OwnerColonyIdRole, "ownerColonyId"}
    };
}

void MapModel::refreshTile(int x, int y)
{
    if (!m_board.isValidPosition(x, y)) {
        return;
    }
    QModelIndex modelIdx = index(y * boardWidth() + x, 0);
    emit dataChanged(modelIdx, modelIdx, {TerrainTypeRole, UnitTypeRole, OwnerColonyIdRole});
}

void MapModel::refreshAll()
{
    emit dataChanged(index(0), index(rowCount() - 1));
}
