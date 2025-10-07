#include "cell.h"
#include "gamefield.h"

#include <gtest/gtest.h>

// Тесты для Cell
TEST(CellTest, Basic)
{
	Cell cell;
	EXPECT_FALSE(cell.isMine());
	EXPECT_FALSE(cell.isOpened());
	EXPECT_FALSE(cell.isFlagged());
	EXPECT_EQ(cell.minesAround(), 0);
}

TEST(CellTest, SetMine)
{
	Cell cell;
	cell.setMine(true);
	EXPECT_TRUE(cell.isMine());
}

TEST(CellTest, SetOpened)
{
	Cell cell;
	cell.setOpened(true);
	EXPECT_TRUE(cell.isOpened());
}

TEST(CellTest, SetFlagged)
{
	Cell cell;
	cell.setFlagged(true);
	EXPECT_TRUE(cell.isFlagged());
}

TEST(CellTest, SetMinesAround)
{
	Cell cell;
	cell.setMinesAround(5);
	EXPECT_EQ(cell.minesAround(), 5);
}

// Простые тесты для GameField
TEST(GameFieldTest, Init)
{
	GameField field(10, 10, 10);
	EXPECT_EQ(field.width(), 10);
	EXPECT_EQ(field.height(), 10);
	EXPECT_EQ(field.mines(), 10);
}

TEST(GameFieldTest, GetCell)
{
	GameField field(2, 2, 0);
	const Cell &cell = field.getCell(0, 0);
	EXPECT_FALSE(cell.isMine());
	EXPECT_FALSE(cell.isOpened());
	EXPECT_FALSE(cell.isFlagged());
}

TEST(GameFieldTest, ToggleFlag)
{
	GameField field(2, 2, 0);
	field.toggleFlag(0, 0);
	EXPECT_TRUE(field.getCell(0, 0).isFlagged());
	field.toggleFlag(0, 0);
	EXPECT_FALSE(field.getCell(0, 0).isFlagged());
}

TEST(GameFieldTest, GetFlagsCount)
{
	GameField field(2, 2, 0);
	EXPECT_EQ(field.getFlagsCount(), 0);
	field.toggleFlag(0, 0);
	EXPECT_EQ(field.getFlagsCount(), 1);
	field.toggleFlag(0, 0);
	EXPECT_EQ(field.getFlagsCount(), 0);
}

TEST(GameFieldTest, MultipleFlags)
{
	GameField field(2, 2, 0);
	field.toggleFlag(0, 0);
	field.toggleFlag(0, 1);
	EXPECT_EQ(field.getFlagsCount(), 2);
}

TEST(GameFieldTest, FlagOnOpenedCell)
{
	GameField field(2, 2, 0);
	field.getCell(0, 0).setOpened(true);
	field.toggleFlag(0, 0);
	EXPECT_FALSE(field.getCell(0, 0).isFlagged());
}

TEST(GameFieldTest, OpenFlaggedCell)
{
	GameField field(2, 2, 0);
	field.toggleFlag(0, 0);
	field.openCell(0, 0);
	EXPECT_FALSE(field.getCell(0, 0).isOpened());
}

TEST(GameFieldTest, CountMinesAround)
{
	GameField field(3, 3, 0);
	field.getCell(0, 0).setMine(true);
	EXPECT_EQ(field.countMinesAround(1, 1), 1);
}

TEST(GameFieldTest, CountMinesAroundCorner)
{
	GameField field(3, 3, 0);
	field.getCell(0, 0).setMine(true);
	EXPECT_EQ(field.countMinesAround(0, 1), 1);
	EXPECT_EQ(field.countMinesAround(1, 0), 1);
}

TEST(GameFieldTest, CountMinesAroundEdge)
{
	GameField field(3, 3, 0);
	field.getCell(1, 0).setMine(true);
	EXPECT_EQ(field.countMinesAround(0, 0), 1);
	EXPECT_EQ(field.countMinesAround(2, 0), 1);
}

TEST(GameFieldTest, CountMinesAroundMultiple)
{
	GameField field(3, 3, 0);
	field.getCell(0, 0).setMine(true);
	field.getCell(2, 2).setMine(true);
	EXPECT_EQ(field.countMinesAround(1, 1), 2);
}

TEST(GameFieldTest, OpenCell)
{
	GameField field(2, 2, 0);
	field.openCell(0, 0);
	EXPECT_TRUE(field.getCell(0, 0).isOpened());
}

TEST(GameFieldTest, OpenCellTwice)
{
	GameField field(2, 2, 0);
	field.openCell(0, 0);
	bool wasOpened = field.getCell(0, 0).isOpened();
	field.openCell(0, 0);
	EXPECT_EQ(field.getCell(0, 0).isOpened(), wasOpened);
}

TEST(GameFieldTest, OpenOutOfBounds)
{
	GameField field(2, 2, 0);
	field.openCell(-1, 0);
	field.openCell(0, -1);
	field.openCell(2, 0);
	field.openCell(0, 2);
}

TEST(GameFieldTest, FlagOutOfBounds)
{
	GameField field(2, 2, 0);
	field.toggleFlag(-1, 0);
	field.toggleFlag(0, -1);
	field.toggleFlag(2, 0);
	field.toggleFlag(0, 2);
}

TEST(GameFieldTest, CountMinesOutOfBounds)
{
	GameField field(2, 2, 0);
	field.countMinesAround(-1, 0);
	field.countMinesAround(0, -1);
	field.countMinesAround(2, 0);
	field.countMinesAround(0, 2);
}

int main(int argc, char **argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
