#pragma once

#include <QObject>
#include <QString>

class GameBoard;
class MapModel;
class Unit;

class GameController : public QObject {
    Q_OBJECT
    Q_PROPERTY(int selectedX READ selectedX NOTIFY selectionChanged)
    Q_PROPERTY(int selectedY READ selectedY NOTIFY selectionChanged)
    Q_PROPERTY(bool hasSelection READ hasSelection NOTIFY selectionChanged)
    Q_PROPERTY(QString selectionInfo READ selectionInfo NOTIFY selectionChanged)
    Q_PROPERTY(int activeColony READ activeColony NOTIFY activeColonyChanged)

public:
    GameController(GameBoard& board, MapModel& model, QObject* parent = nullptr);

    int selectedX() const;
    int selectedY() const;
    bool hasSelection() const;
    int activeColony() const;
    QString selectionInfo() const;

    Q_INVOKABLE void handleTileClick(int x, int y);
    Q_INVOKABLE void clearSelection();
    Q_INVOKABLE void selectTile(int x, int y);
    Q_INVOKABLE void endTurn();

signals:
    void selectionChanged();
    void actionRejected(const QString& reason);
    void activeColonyChanged();

private:
    Unit* selectedUnit() const;
    void moveSelectedUnit(int x, int y);

    GameBoard& m_board;
    MapModel& m_model;
    int m_selectedX = -1;
    int m_selectedY = -1;
    int m_activeColony = 1;
};
