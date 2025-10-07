#include "cell.h"

Cell::Cell() : m_isMine(false), m_isOpened(false), m_isFlagged(false), m_minesAround(0) {}

void Cell::setMine(bool mine)
{
	m_isMine = mine;
}
bool Cell::isMine() const
{
	return m_isMine;
}

void Cell::setOpened(bool opened)
{
	m_isOpened = opened;
}
bool Cell::isOpened() const
{
	return m_isOpened;
}

void Cell::setFlagged(bool flagged)
{
	m_isFlagged = flagged;
}
bool Cell::isFlagged() const
{
	return m_isFlagged;
}

void Cell::setMinesAround(int count)
{
	m_minesAround = count;
}
int Cell::minesAround() const
{
	return m_minesAround;
}
