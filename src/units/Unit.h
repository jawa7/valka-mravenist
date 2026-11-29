#pragma once

#include <memory>
#include "UnitType.h"

class GameBoard;

class Unit {
public:
    Unit(int id, int ownerColonyId, int maxHp, int baseAttack,
         int baseDefense, int movementRange, int maxActionPoints);
    virtual ~Unit();
    Unit(const Unit&) = delete;
    Unit& operator=(const Unit&) = delete;

    virtual UnitType getType() const = 0;
    int getId() const { return m_id; }
    int getOwnerColonyId() const { return m_ownerColonyId; }
    int getCurrentHp() const { return m_currentHp; }
    int getMaxHp() const { return m_maxHp; }
    int getBaseAttack() const { return m_baseAttack; }
    int getBaseDefense() const { return m_baseDefense; }
    int getEffectiveDefense() const;
    int getMovementRange() const { return m_movementRange; }
    int getActionPoints() const { return m_actionPoints; }
    int getMaxActionPoints() const { return m_maxActionPoints; }
    bool isAlive() const { return m_currentHp > 0; }
    bool isPlaced() const;
    int getX() const { return isPlaced() ? m_x : -1; }
    int getY() const { return isPlaced() ? m_y : -1; }

    bool placeOnBoard(GameBoard& board, int x, int y);
    void removeFromBoard();
    virtual bool canMoveTo(int x, int y) const;
    virtual bool moveTo(int x, int y);
    virtual void takeDamage(int damage);
    virtual void resetActionPoints();

private:
    int m_id;
    int m_ownerColonyId;
    int m_currentHp;
    int m_maxHp;
    int m_baseAttack;
    int m_baseDefense;
    int m_movementRange;
    int m_actionPoints;
    int m_maxActionPoints;
    GameBoard* m_board = nullptr;
    std::weak_ptr<int> m_boardLifetime;
    int m_x = -1;
    int m_y = -1;
};
