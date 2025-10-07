#pragma once
#include "cell.h"

#include <QVector>

class GameField
{
  public:
	GameField() :
		m_width(9), m_height(9), m_mines(10), m_firstMove(true), m_gameOver(false), m_openedCells(0),
		m_debugMode(false), m_reverseTimer(false), m_flagsCount(0)
	{
		resetField();
	}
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
	void setFirstMove(bool value) { m_firstMove = value; }
	void openAllMines();
	int getMinesCount() const { return m_mines; }
	void setMinesCount(int count) { m_mines = count; }
	int getFlagsCount() const { return m_flagsCount; }
	void setFlagsCount(int count) { m_flagsCount = count; }
	bool isDebugMode() const { return m_debugMode; }
	void setDebugMode(bool value) { m_debugMode = value; }
	bool isReverseTimer() const { return m_reverseTimer; }
	void setReverseTimer(bool value) { m_reverseTimer = value; }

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
	bool isValidPosition(int x, int y) const;
};
