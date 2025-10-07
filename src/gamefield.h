#ifndef GAMEFIELD_H
#define GAMEFIELD_H

#include "../include/cell.h"

#include <QVector>

class GameField
{
  public:
	GameField(int width, int height, int mines);
	void resetField();
	void placeMines(int safeX, int safeY);
	void openCell(int x, int y);
	void openEmptyCells(int x, int y);
	void toggleFlag(int x, int y);
	int countMinesAround(int x, int y) const;
	bool isWin() const;
	bool isLose() const;
	const Cell& getCell(int x, int y) const;
	Cell& getCell(int x, int y);
	int width() const;
	int height() const;
	int mines() const;
	bool isFirstMove() const;
	int getFlagsCount() const;
	void openAllMines();
	void setDebugMode(bool debug) { m_debugMode = debug; }
	bool isDebugMode() const { return m_debugMode; }
	void setReverseTimer(bool reverse) { m_reverseTimer = reverse; }
	bool isReverseTimer() const { return m_reverseTimer; }
	void setFirstMove(bool firstMove) { m_firstMove = firstMove; }
	void setMinesCount(int count) { m_mines = count; }
	int getMinesCount() const { return m_mines; }
	void setFlagsCount(int count) { m_flagsCount = count; }

  private:
	QVector< QVector< Cell > > m_field;
	int m_width;
	int m_height;
	int m_mines;
	bool m_firstMove;
	bool m_gameOver;
	int m_openedCells;
	bool m_debugMode;
	bool m_reverseTimer;
	int m_flagsCount;
};

#endif	  // GAMEFIELD_H
