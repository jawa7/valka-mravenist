#include "Unit.h"
#include "GameBoard.h"
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <vector>

Unit::Unit(int id, int ownerColonyId, int maxHp, int baseAttack,
           int baseDefense, int movementRange, int maxActionPoints)
    : m_id(id), m_ownerColonyId(ownerColonyId), m_currentHp(maxHp),
      m_maxHp(maxHp), m_baseAttack(baseAttack), m_baseDefense(baseDefense),
      m_movementRange(movementRange), m_actionPoints(maxActionPoints),
      m_maxActionPoints(maxActionPoints) {
    if (id < 0 || ownerColonyId < 0 || maxHp <= 0 || baseAttack < 0 ||
        baseDefense < 0 || movementRange < 0 || maxActionPoints < 0) {
        throw std::invalid_argument("Neplatne parametry jednotky");
    }
}

Unit::~Unit() {
    removeFromBoard();
}

bool Unit::isPlaced() const {
    return m_board && !m_boardLifetime.expired() &&
           m_board->getTile(m_x, m_y)->getUnit() == this;
}

int Unit::getEffectiveDefense() const {
    if (!isPlaced()) return m_baseDefense;
    return m_baseDefense + m_board->getTile(m_x, m_y)->getTerrain().getDefenseBonus();
}

bool Unit::placeOnBoard(GameBoard& board, int x, int y) {
    if (!isAlive() || isPlaced() || !board.isValidPosition(x, y)) return false;
    Tile* tile = board.getTile(x, y);
    if (!tile->getTerrain().isPassableFor(getType()) || !tile->placeUnit(this)) {
        return false;
    }
    m_board = &board;
    m_boardLifetime = board.getLifetimeToken();
    m_x = x;
    m_y = y;
    return true;
}

void Unit::removeFromBoard() {
    if (isPlaced()) m_board->getTile(m_x, m_y)->removeUnit();
    m_board = nullptr;
    m_boardLifetime.reset();
    m_x = m_y = -1;
}

bool Unit::canMoveTo(int x, int y) const {
    if (!isAlive() || !isPlaced() || m_actionPoints <= 0 ||
        !m_board->isValidPosition(x, y) || (x == m_x && y == m_y)) return false;

    // Pro každé pole si pamatujeme největší zbývající dosah.
    std::vector<std::vector<int>> remaining(m_board->getHeight(),
        std::vector<int>(m_board->getWidth(), -1));
    std::queue<Tile*> pending;
    remaining[m_y][m_x] = m_movementRange;
    pending.push(m_board->getTile(m_x, m_y));

    while (!pending.empty()) {
        Tile* tile = pending.front();
        pending.pop();
        int budget = remaining[tile->getY()][tile->getX()];
        for (Tile* next : m_board->getNeighbors(tile->getX(), tile->getY())) {
            if (next->isOccupied() || !next->getTerrain().isPassableFor(getType())) continue;
            int cost = next->getTerrain().getMovementCost();
            if (cost < 0 || cost > budget) continue;
            int& best = remaining[next->getY()][next->getX()];
            if (budget - cost <= best) continue;
            if (next->getX() == x && next->getY() == y) return true;
            best = budget - cost;
            pending.push(next);
        }
    }
    return false;
}

bool Unit::moveTo(int x, int y) {
    if (!canMoveTo(x, y)) return false;
    Tile* destination = m_board->getTile(x, y);
    if (!destination->placeUnit(this)) return false;
    m_board->getTile(m_x, m_y)->removeUnit();
    m_x = x;
    m_y = y;
    --m_actionPoints;
    return true;
}

void Unit::takeDamage(int damage) {
    if (!isAlive() || damage <= 0) return;
    m_currentHp -= std::min(damage, m_currentHp);
    if (!isAlive()) {
        m_actionPoints = 0;
        removeFromBoard();
    }
}

void Unit::resetActionPoints() {
    m_actionPoints = isAlive() ? m_maxActionPoints : 0;
}
