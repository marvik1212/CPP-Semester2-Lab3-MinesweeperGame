#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include "difficultysettings.h"
#include "gamefield.h"

#include <QLabel>
#include <QMenuBar>
#include <QPushButton>
#include <QTimer>
#include <QToolBar>
#include <QVector>
#include <QWidget>

class GameWindow : public QWidget
{
	Q_OBJECT

  public:
	explicit GameWindow(QWidget* parent = nullptr);
	~GameWindow();

  protected:
	void keyPressEvent(QKeyEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;
	bool eventFilter(QObject* obj, QEvent* event) override;
	void closeEvent(QCloseEvent* event) override;

  private slots:
	void newGame();
	void changeDifficulty();
	void showRules();
	void showAbout();
	void showSettings();
	void updateTimer();
	void onCellClicked();
	void onCellRightClicked();
	void toggleReverseTimer();
	void autoLoad();
	void saveGame();
	void loadGame();
	void quickSave();
	void quickLoad();
	void saveGameToFile(const QString& filename);
	bool loadGameFromFile(const QString& filename);
	void autoSave();
	void checkWinCondition();
	void updateMinesLabel();
	void updateField();
	void updateMinesCounter();

  private:
	void setupMenu();
	void setupToolBar();
	void setupField();
	void initField(const DifficultySettings& settings, bool generateNewField = true);
	void updateGrid();
	void connectButton(QPushButton* btn);
	void resizeField(int rows, int cols);

	GameField m_field;
	int m_rows;
	int m_cols;
	QMenuBar* m_menuBar;
	QToolBar* m_toolBar;
	QLabel* m_minesLabel;
	QLabel* m_timerLabel;
	QTimer* m_gameTimer;
	int m_seconds;
	DifficultySettings m_currentSettings;
	QVector< QVector< QPushButton* > > m_buttons;
	QLabel* m_smileLabel;
	QAction* m_reverseTimerAction;
	QString m_quickSaveFile;
	QMenu* m_gameMenu;
	QAction* m_newGameAction;
	QAction* m_difficultyAction;
	QAction* m_saveGameAction;
	QAction* m_loadGameAction;
	QAction* m_quickSaveAction;
	QAction* m_quickLoadAction;
	QAction* m_exitAction;
	QMenu* m_helpMenu;
	QAction* m_rulesAction;
	QAction* m_aboutAction;
};

#endif	  // GAMEWINDOW_H
