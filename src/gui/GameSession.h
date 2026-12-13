#pragma once

#include <memory>
#include <vector>
#include "GameBoard.h"
#include "GameController.h"
#include "MapModel.h"
#include "Unit.h"

class GameSession {
public:
    GameSession();

    MapModel& mapModel();
    GameController& controller();
    const GameBoard& board() const;

private:
    void addWorker(int colonyId, int x, int y);

    std::unique_ptr<GameBoard> m_board;
    std::vector<std::unique_ptr<Unit>> m_units;
    MapModel m_mapModel;
    GameController m_controller;
};
