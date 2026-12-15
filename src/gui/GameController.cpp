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

int GameController::activeColony() const
{
    return m_activeColony;
}

QString GameController::selectionInfo() const
{
    if (!hasSelection()) {
        return QStringLiteral("Klikněte na políčko mapy.");
    }

    QString info = QStringLiteral("Souřadnice: [%1, %2]").arg(m_selectedX).arg(m_selectedY);
    Unit* unit = selectedUnit();
    if (unit) {
        info += QStringLiteral("\nDělnice kolonie %1").arg(unit->getOwnerColonyId());
        info += QStringLiteral("\nŽivoty: %1/%2").arg(unit->getCurrentHp()).arg(unit->getMaxHp());
        info += QStringLiteral("\nAkční body: %1/%2").arg(unit->getActionPoints()).arg(unit->getMaxActionPoints());
    }
    return info;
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
    if (unit->getOwnerColonyId() != m_activeColony) {
        emit actionRejected(QStringLiteral("Tato jednotka teď není na tahu."));
        return;
    }
    if (!unit->moveTo(x, y)) {
        emit actionRejected(QStringLiteral("Sem se jednotka nedostane."));
        return;
    }

    m_model.refreshTile(m_selectedX, m_selectedY);
    m_model.refreshTile(x, y);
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

void GameController::endTurn()
{
    clearSelection();
    m_activeColony = m_activeColony == 1 ? 2 : 1;

    for (int i = 0; i < m_board.getTileCount(); ++i) {
        Unit* unit = m_board.getTileAt(i)->getUnit();
        if (unit && unit->getOwnerColonyId() == m_activeColony) {
            unit->resetActionPoints();
        }
    }
    emit activeColonyChanged();
}

void GameController::reset()
{
    clearSelection();
    m_activeColony = 1;
    emit activeColonyChanged();
}
