#include "gamefield.h"

#include <QRandomGenerator>

GameField::GameField(int width, int height, int mines) :
	m_width(width), m_height(height), m_mines(mines), m_firstMove(true), m_gameOver(false), m_openedCells(0),
	m_debugMode(false), m_reverseTimer(false), m_flagsCount(0)
{
	resetField();
}

void GameField::resetField()
{
	m_field = QVector< QVector< Cell > >(m_height, QVector< Cell >(m_width));
	m_firstMove = true;
	m_gameOver = false;
	m_openedCells = 0;
}

void GameField::placeMines(int safeX, int safeY)
{
	// Очищаем поле
	for (int y = 0; y < m_height; ++y)
	{
		for (int x = 0; x < m_width; ++x)
		{
			m_field[y][x].setMine(false);
			m_field[y][x].setMinesAround(0);
		}
	}

	// Генерируем мины
	int placedMines = 0;
	while (placedMines < m_mines)
	{
		int x = QRandomGenerator::global()->bounded(m_width);
		int y = QRandomGenerator::global()->bounded(m_height);

		// Пропускаем безопасную зону и уже занятые клетки
		if (abs(x - safeX) <= 1 && abs(y - safeY) <= 1)
			continue;
		if (m_field[y][x].isMine())
			continue;

		// Устанавливаем мину
		m_field[y][x].setMine(true);
		placedMines++;
	}

	// После размещения всех мин подсчитываем количество мин вокруг каждой клетки
	for (int y = 0; y < m_height; ++y)
	{
		for (int x = 0; x < m_width; ++x)
		{
			if (!m_field[y][x].isMine())
			{
				m_field[y][x].setMinesAround(countMinesAround(x, y));
			}
		}
	}
}

void GameField::openCell(int x, int y)
{
	// Проверяем границы поля
	if (x < 0 || y < 0 || x >= m_width || y >= m_height)
	{
		return;
	}

	// Проверяем, что клетка не открыта и не помечена флагом
	if (m_field[y][x].isOpened() || m_field[y][x].isFlagged())
	{
		return;
	}

	// При первом ходе расставляем мины
	if (m_firstMove)
	{
		placeMines(x, y);
		m_firstMove = false;
	}

	// Открываем клетку
	m_field[y][x].setOpened(true);
	m_openedCells++;

	// Если попали на мину - игра проиграна
	if (m_field[y][x].isMine())
	{
		m_gameOver = true;
		return;
	}

	// Если вокруг нет мин - открываем соседние клетки
	if (m_field[y][x].minesAround() == 0)
	{
		openEmptyCells(x, y);
	}
}

void GameField::openEmptyCells(int x, int y)
{
	// Проверяем границы поля
	if (x < 0 || y < 0 || x >= m_width || y >= m_height)
	{
		return;
	}

	for (int dy = -1; dy <= 1; ++dy)
	{
		for (int dx = -1; dx <= 1; ++dx)
		{
			int nx = x + dx;
			int ny = y + dy;

			// Пропускаем текущую клетку
			if (dx == 0 && dy == 0)
				continue;

			// Проверяем границы поля
			if (nx < 0 || ny < 0 || nx >= m_width || ny >= m_height)
				continue;

			// Открываем только закрытые и неотмеченные флагом клетки
			if (!m_field[ny][nx].isOpened() && !m_field[ny][nx].isFlagged())
			{
				m_field[ny][nx].setOpened(true);
				m_openedCells++;

				// Если открыли пустую клетку - продолжаем рекурсивно
				if (m_field[ny][nx].minesAround() == 0)
				{
					openEmptyCells(nx, ny);
				}
			}
		}
	}
}

void GameField::toggleFlag(int x, int y)
{
	if (x < 0 || y < 0 || x >= m_width || y >= m_height)
		return;
	if (m_field[y][x].isOpened())
		return;

	bool wasFlagged = m_field[y][x].isFlagged();
	m_field[y][x].setFlagged(!wasFlagged);

	// Обновляем счетчик флагов
	if (wasFlagged)
	{
		m_flagsCount--;
	}
	else
	{
		m_flagsCount++;
	}
}

int GameField::countMinesAround(int x, int y) const
{
	int count = 0;
	for (int dy = -1; dy <= 1; ++dy)
	{
		for (int dx = -1; dx <= 1; ++dx)
		{
			int nx = x + dx, ny = y + dy;
			if (dx == 0 && dy == 0)
				continue;
			if (nx < 0 || ny < 0 || nx >= m_width || ny >= m_height)
				continue;
			if (m_field[ny][nx].isMine())
				count++;
		}
	}
	return count;
}

bool GameField::isWin() const
{
	for (int y = 0; y < m_height; ++y)
	{
		for (int x = 0; x < m_width; ++x)
		{
			const Cell& cell = m_field[y][x];
			// Если клетка не мина и не открыта - игра не закончена
			if (!cell.isMine() && !cell.isOpened())
			{
				return false;
			}
		}
	}
	return true;
}

bool GameField::isLose() const
{
	return m_gameOver;
}

const Cell& GameField::getCell(int x, int y) const
{
	return m_field[y][x];
}

Cell& GameField::getCell(int x, int y)
{
	return m_field[y][x];
}

int GameField::width() const
{
	return m_width;
}
int GameField::height() const
{
	return m_height;
}
int GameField::mines() const
{
	return m_mines;
}
bool GameField::isFirstMove() const
{
	return m_firstMove;
}

void GameField::openAllMines()
{
	for (int i = 0; i < m_height; ++i)
	{
		for (int j = 0; j < m_width; ++j)
		{
			if (m_field[i][j].isMine())
			{
				m_field[i][j].setOpened(true);
			}
		}
	}
	m_gameOver = true;
}
