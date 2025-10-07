#pragma once

class Cell
{
  public:
	Cell();
	void setMine(bool mine);
	bool isMine() const;

	void setOpened(bool opened);
	bool isOpened() const;

	void setFlagged(bool flagged);
	bool isFlagged() const;

	void setMinesAround(int count);
	int minesAround() const;

  private:
	bool m_isMine;
	bool m_isOpened;
	bool m_isFlagged;
	int m_minesAround;
};
