#include "GameController.h"

#include <QString>
#include "GameBoard.h"
#include "MapModel.h"
#include "Unit.h"

GameController::GameController(GameBoard& board, MapModel& model, QObject* parent)
    : QObject(parent), m_board(board), m_model(model)
{
}

int GameController::selectedX() const
{
    return m_selectedX;
}

int GameController::selectedY() const
{
    return m_selectedY;
}

bool GameController::hasSelection() const
{
    return m_selectedX >= 0 && m_selectedY >= 0;
}

Unit* GameController::selectedUnit() const
{
    if (!hasSelection()) {
        return nullptr;
    }
    return m_board.getTile(m_selectedX, m_selectedY)->getUnit();
}

void GameController::handleTileClick(int x, int y)
{
    if (!m_board.isValidPosition(x, y)) {
        emit actionRejected(QStringLiteral("Políčko je mimo mapu."));
        return;
    }

    if (m_selectedX == x && m_selectedY == y) {
        return;
    }

    if (selectedUnit() && !m_board.getTile(x, y)->hasUnit()) {
        moveSelectedUnit(x, y);
        return;
    }

    m_selectedX = x;
    m_selectedY = y;
    emit selectionChanged();
}

void GameController::moveSelectedUnit(int x, int y)
{
    Unit* unit = selectedUnit();
    if (!unit->moveTo(x, y)) {
        emit actionRejected(QStringLiteral("Sem se jednotka nedostane."));
        return;
    }

    m_model.refreshTiles(m_selectedX, m_selectedY, x, y);
    m_selectedX = x;
    m_selectedY = y;
    emit selectionChanged();
}

void GameController::clearSelection()
{
    if (!hasSelection()) {
        return;
    }

    m_selectedX = -1;
    m_selectedY = -1;
    emit selectionChanged();
}

void GameController::selectTile(int x, int y)
{
    handleTileClick(x, y);
}
