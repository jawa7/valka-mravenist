#include "GameSession.h"
#include "TestMapFactory.h"
#include "WorkerAnt.h"

GameSession::GameSession()
    : m_board(TestMapFactory::create()),
      m_mapModel(*m_board),
      m_controller(*m_board, m_mapModel)
{
    newGame();
}

void GameSession::newGame()
{
    m_controller.reset();
    m_units.clear();
    addWorker(1, 1, 1);
    addWorker(1, 1, 3);
    addWorker(2, 8, 4);
    addWorker(2, 8, 6);
    m_mapModel.refreshAll();
}

void GameSession::addWorker(int colonyId, int x, int y)
{
    int id = static_cast<int>(m_units.size()) + 1;
    auto worker = std::make_unique<WorkerAnt>(id, colonyId);
    if (worker->placeOnBoard(*m_board, x, y)) {
        m_units.push_back(std::move(worker));
    }
}

MapModel& GameSession::mapModel()
{
    return m_mapModel;
}

GameController& GameSession::controller()
{
    return m_controller;
}

const GameBoard& GameSession::board() const
{
    return *m_board;
}
