#pragma once
#include "Unit.h"

class WorkerAnt final : public Unit {
public:
    static constexpr int DefaultMaxHp = 10;
    static constexpr int DefaultAttack = 2;
    static constexpr int DefaultDefense = 1;
    static constexpr int DefaultMovementRange = 3;
    static constexpr int DefaultActionPoints = 2;

    WorkerAnt(int id, int ownerColonyId);
    UnitType getType() const override;
};
