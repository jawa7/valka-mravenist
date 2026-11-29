#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <memory>
#include <stdexcept>
#include "GameBoard.h"
#include "RockTerrain.h"
#include "WorkerAnt.h"

class Chamber {};

class Beetle : public Unit {
public:
    Beetle() : Unit(3, 1, 10, 1, 1, 3, 2) {}
    UnitType getType() const override { return UnitType::WaterBeetle; }
};

static void testMovement() {
    GameBoard board(5, 3);
    WorkerAnt ant(1, 0);
    assert(ant.getId() == 1 && ant.getOwnerColonyId() == 0);
    assert(ant.getType() == UnitType::Worker);
    assert(ant.getCurrentHp() == ant.getMaxHp());
    assert(!ant.placeOnBoard(board, -1, 0));
    assert(ant.placeOnBoard(board, 0, 0));
    assert(!ant.placeOnBoard(board, 1, 0));
    assert(!ant.moveTo(0, 0));
    assert(!ant.moveTo(4, 0));
    assert(ant.moveTo(2, 0));
    assert(board.getTile(0, 0)->getUnit() == nullptr);
    assert(board.getTile(2, 0)->getUnit() == &ant);
    assert(ant.getX() == 2 && ant.getY() == 0);
    assert(ant.moveTo(2, 1));
    assert(ant.getActionPoints() == 0);
    assert(!ant.moveTo(3, 1));
    ant.resetActionPoints();
    assert(ant.moveTo(3, 1));
    ant.takeDamage(-1);
    assert(ant.getCurrentHp() == ant.getMaxHp());
    ant.takeDamage(2);
    assert(ant.getCurrentHp() == ant.getMaxHp() - 2);
    ant.takeDamage(100);
    assert(!ant.isAlive() && !ant.isPlaced());
    assert(board.getTile(3, 1)->getUnit() == nullptr);
    ant.resetActionPoints();
    assert(ant.getActionPoints() == 0);
}

static void testTerrainAndObstacles() {
    GameBoard board(4, 2);
    WorkerAnt ant(1, 0), blocker(2, 1);
    Chamber chamber;
    board.setTerrain(1, 0, std::make_unique<RockTerrain>());
    board.setTerrain(2, 0, std::make_unique<RockTerrain>());
    assert(ant.placeOnBoard(board, 0, 0));
    assert(blocker.placeOnBoard(board, 0, 1));
    assert(!ant.canMoveTo(2, 0));
    assert(ant.moveTo(1, 0));
    assert(ant.getEffectiveDefense() == ant.getBaseDefense() + 1);
    assert(board.getTile(1, 1)->placeChamber(&chamber));
    assert(!ant.canMoveTo(1, 1));
    Beetle beetle;
    assert(!beetle.placeOnBoard(board, 2, 0));
    assert(beetle.placeOnBoard(board, 3, 0));
    assert(!beetle.canMoveTo(2, 0));
    assert(!beetle.canMoveTo(1, 0));
    assert(board.getTile(1, 1)->removeChamber() == &chamber);
}

static void testDetour() {
    GameBoard board(3, 2);
    WorkerAnt ant(1, 0), blocker(2, 1);
    assert(ant.placeOnBoard(board, 0, 0));
    assert(blocker.placeOnBoard(board, 1, 0));
    assert(ant.canMoveTo(1, 1));
    assert(!ant.canMoveTo(2, 0));
    blocker.removeFromBoard();
    board.setTerrain(1, 0, std::make_unique<RockTerrain>());
    assert(ant.canMoveTo(2, 0));
    assert(ant.moveTo(2, 0));
}

static void testLifetime() {
    GameBoard board(2, 2);
    {
        WorkerAnt ant(1, 0);
        assert(ant.placeOnBoard(board, 0, 0));
    }
    assert(!board.getTile(0, 0)->hasUnit());
    WorkerAnt ant(2, 0);
    {
        GameBoard temporary(2, 2);
        assert(ant.placeOnBoard(temporary, 1, 1));
    }
    assert(!ant.isPlaced() && ant.getX() == -1);
    assert(!ant.moveTo(0, 0));
    assert(ant.placeOnBoard(board, 1, 1));
    ant.removeFromBoard();
    assert(!board.getTile(1, 1)->hasUnit());
}

int main() {
    testMovement();
    testTerrainAndObstacles();
    testDetour();
    testLifetime();
}
