#include "gamewindow.h"

#include "difficultydialog.h"

#include <QAction>
#include <QApplication>
#include <QDebug>
#include <QFileDialog>
#include <QFont>
#include <QFontMetrics>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPushButton>
#include <QScreen>
#include <QSettings>
#include <QSizePolicy>
#include <QTimer>
#include <QToolBar>
#include <QVBoxLayout>

GameWindow::GameWindow(QWidget* parent) :
	QWidget(parent), m_field(), m_rows(9), m_cols(9), m_menuBar(nullptr), m_toolBar(nullptr), m_minesLabel(nullptr),
	m_timerLabel(nullptr), m_gameTimer(nullptr), m_seconds(0), m_currentSettings(DifficultySettings::beginner()),
	m_quickSaveFile(), m_smileLabel(nullptr), m_gameMenu(nullptr), m_newGameAction(nullptr), m_difficultyAction(nullptr),
	m_saveGameAction(nullptr), m_loadGameAction(nullptr), m_quickSaveAction(nullptr), m_quickLoadAction(nullptr),
	m_exitAction(nullptr), m_helpMenu(nullptr), m_rulesAction(nullptr), m_aboutAction(nullptr), m_reverseTimerAction(nullptr)
{
	// Проверяем аргументы командной строки
	QStringList args = QCoreApplication::arguments();
	if (args.contains("-dbg"))
	{
		m_field.setDebugMode(true);
	}

	// Устанавливаем размер окна
	resize(800, 600);

	// Создаем меню
	setupMenu();

	// Создаем панель инструментов
	setupToolBar();

	// Создаем поле
	setupField();

	// Инициализируем поле с настройками по умолчанию
	initField(m_currentSettings);

	// Пытаемся загрузить автосохранение
	autoLoad();

	// Устанавливаем фильтр событий для кнопок
	for (auto& row : m_buttons)
	{
		for (auto* btn : row)
		{
			btn->installEventFilter(this);
		}
	}

	// Устанавливаем фокус на окно для работы хоткеев
	setFocusPolicy(Qt::StrongFocus);

	// 1. В конструкторе после autoLoad() добавляю:
	if (!args.contains("-dbg"))
	{
		m_field.setDebugMode(false);
	}
}

GameWindow::~GameWindow()
{
	// Останавливаем таймер
	if (m_gameTimer)
	{
		m_gameTimer->stop();
		delete m_gameTimer;
	}

	// Удаляем счетчики
	if (m_minesLabel)
	{
		delete m_minesLabel;
	}
	if (m_timerLabel)
	{
		delete m_timerLabel;
	}

	// Удаляем кнопки
	for (auto& row : m_buttons)
	{
		for (auto btn : row)
		{
			delete btn;
		}
	}
	m_buttons.clear();

	// Удаляем меню и тулбар
	if (m_menuBar)
	{
		delete m_menuBar;
	}
	if (m_toolBar)
	{
		delete m_toolBar;
	}
}

void GameWindow::initField(const DifficultySettings& settings, bool generateNewField)
{
	// Останавливаем таймер если он запущен
	if (m_gameTimer && m_gameTimer->isActive())
	{
		m_gameTimer->stop();
	}

	// Удаляем старые счетчики
	if (m_minesLabel)
	{
		delete m_minesLabel;
		m_minesLabel = nullptr;
	}
	if (m_timerLabel)
	{
		delete m_timerLabel;
		m_timerLabel = nullptr;
	}

	// Сбрасываем счетчики
	m_seconds = 0;

	// Удаляем старые кнопки
	for (auto& row : m_buttons)
	{
		for (auto btn : row)
		{
			delete btn;
		}
	}
	m_buttons.clear();

	// Создаем новое поле
	if (generateNewField)
	{
		// Создаем новое поле с минами
		m_field = GameField(settings.width, settings.height, settings.mines);
	}
	else
	{
		// Создаем пустое поле
		m_field = GameField(settings.width, settings.height, 0);
		// Инициализируем пустое поле
		m_field.resetField();
		// Отключаем генерацию мин при первом ходе
		m_field.setFirstMove(false);
	}

	m_rows = settings.height;
	m_cols = settings.width;
	m_currentSettings = settings;

	// Создаем кнопки
	m_buttons.resize(m_rows);
	for (int i = 0; i < m_rows; ++i)
	{
		m_buttons[i].resize(m_cols);
		for (int j = 0; j < m_cols; ++j)
		{
			QPushButton* btn = new QPushButton(this);
			btn->setFixedSize(48, 48);
			btn->setStyleSheet("QPushButton { background-color: #c0c0c0; border: 1px solid #808080; }");
			btn->setProperty("row", i);
			btn->setProperty("col", j);
			connectButton(btn);
			m_buttons[i][j] = btn;
		}
	}

	// Обновляем сетку
	updateGrid();

	// Устанавливаем фиксированный размер окна
	int windowWidth = m_cols * 48 + 40;
	int windowHeight = m_rows * 48 + 120;
	setFixedSize(windowWidth, windowHeight);

	// Центрируем окно на экране
	QScreen* screen = QApplication::primaryScreen();
	QRect screenGeometry = screen->geometry();
	int x = (screenGeometry.width() - width()) / 2;
	int y = (screenGeometry.height() - height()) / 2;
	move(x, y);

	// Обновляем счетчики
	m_minesLabel->setText(QString("💣: %1").arg(settings.mines));
	m_timerLabel->setText("⏱: 0");

	// Сбрасываем состояние обратного таймера при новой игре
	m_field.setReverseTimer(false);
	m_reverseTimerAction->setChecked(false);

	// Везде после initField(...), loadGameFromFile(...), autoLoad(...), newGame(), changeDifficulty() добавляю:
	QStringList args = QCoreApplication::arguments();
	if (!args.contains("-dbg"))
	{
		m_field.setDebugMode(false);
	}
}

void GameWindow::setupMenu()
{
	m_menuBar = new QMenuBar(this);

	// Game menu
	m_gameMenu = m_menuBar->addMenu("Игра");
	m_newGameAction = m_gameMenu->addAction("Новая игра");
	m_difficultyAction = m_gameMenu->addAction("Сложность");
	m_reverseTimerAction = m_gameMenu->addAction("Обратный таймер");
	m_reverseTimerAction->setCheckable(true);
	m_gameMenu->addSeparator();
	m_saveGameAction = m_gameMenu->addAction("Сохранить игру");
	m_loadGameAction = m_gameMenu->addAction("Загрузить игру");
	m_quickSaveAction = m_gameMenu->addAction("Быстрое сохранение");
	m_quickLoadAction = m_gameMenu->addAction("Быстрая загрузка");
	m_gameMenu->addSeparator();
	m_exitAction = m_gameMenu->addAction("Выход");

	// Help menu
	m_helpMenu = m_menuBar->addMenu("Справка");

	// Connect actions
	connect(m_newGameAction, &QAction::triggered, this, &GameWindow::newGame);
	connect(m_difficultyAction, &QAction::triggered, this, &GameWindow::changeDifficulty);
	connect(m_reverseTimerAction, &QAction::triggered, this, &GameWindow::toggleReverseTimer);
	connect(m_saveGameAction, &QAction::triggered, this, &GameWindow::saveGame);
	connect(m_loadGameAction, &QAction::triggered, this, &GameWindow::loadGame);
	connect(m_quickSaveAction, &QAction::triggered, this, &GameWindow::quickSave);
	connect(m_quickLoadAction, &QAction::triggered, this, &GameWindow::quickLoad);
	connect(m_exitAction, &QAction::triggered, qApp, &QApplication::quit);
	connect(m_helpMenu, &QMenu::aboutToShow, this, &GameWindow::showRules);

	// Set shortcuts
	m_newGameAction->setShortcut(QKeySequence("Ctrl+N"));
	m_saveGameAction->setShortcut(QKeySequence("Ctrl+S"));
	m_loadGameAction->setShortcut(QKeySequence("Ctrl+O"));
	m_quickSaveAction->setShortcut(QKeySequence("F5"));
	m_quickLoadAction->setShortcut(QKeySequence("F9"));
	m_exitAction->setShortcut(QKeySequence("Ctrl+Q"));
	m_reverseTimerAction->setShortcut(QKeySequence("Ctrl+T"));
}

void GameWindow::setupToolBar()
{
	// Не используем тулбар
	m_toolBar = nullptr;
}

void GameWindow::newGame()
{
	m_field = GameField(m_currentSettings.width, m_currentSettings.height, m_currentSettings.mines);
	m_seconds = 0;
	m_timerLabel->setText("⏱: 0");
	m_minesLabel->setText("💣: " + QString::number(m_currentSettings.mines));
	m_gameTimer->stop();
	updateField();

	// Везде после initField(...), loadGameFromFile(...), autoLoad(...), newGame(), changeDifficulty() добавляю:
	QStringList args = QCoreApplication::arguments();
	if (!args.contains("-dbg"))
	{
		m_field.setDebugMode(false);
	}
}

void GameWindow::showSettings()
{
	QMessageBox::information(this, "Настройки", "Здесь будут настройки игры");
}

void GameWindow::showRules()
{
	QMessageBox::information(
		this,
		"Правила и горячие клавиши",
		"Правила игры:\n"
		"1. ЛКМ — открыть клетку\n"
		"2. ПКМ — поставить/снять флаг\n"
		"3. СКМ — быстрое открытие вокруг числа (если все мины отмечены флагами)\n"
		"4. Первая открытая клетка не может быть миной\n"
		"5. Если открыта клетка без мин вокруг — автоматически открываются все соседние пустые клетки\n"
		"6. Победа — если открыты все клетки без мин\n"
		"7. Проигрыш — если открыта мина\n"
		"\nГорячие клавиши:\n"
		"Ctrl+N — новая игра\n"
		"Ctrl+S — сохранить игру\n"
		"Ctrl+O — загрузить игру\n"
		"F5 — быстрое сохранение\n"
		"F9 — быстрая загрузка\n"
		"Ctrl+Q — выход\n"
		"Ctrl+T — режим обратного таймера\n"
		"F1 — правила\n");
}

void GameWindow::showAbout()
{
	QMessageBox::about(
		this,
		"About Minesweeper",
		"Minesweeper v1.0\n\n"
		"A classic minesweeper game implementation\n"
		"Created as a programming exercise");
}

void GameWindow::setupField()
{
	QVBoxLayout* mainLayout = new QVBoxLayout(this);
	mainLayout->setMenuBar(m_menuBar);

	// Добавляем верхнюю панель со счётчиками
	QHBoxLayout* topLayout = new QHBoxLayout();

	m_minesLabel = new QLabel("💣: 10", this);
	m_minesLabel->setStyleSheet("font-size: 24px; padding: 5px;");
	m_minesLabel->setMinimumWidth(120);
	topLayout->addWidget(m_minesLabel);

	topLayout->addStretch();

	m_timerLabel = new QLabel("⏱: 0", this);
	m_timerLabel->setStyleSheet("font-size: 24px; padding: 5px;");
	m_timerLabel->setMinimumWidth(120);
	topLayout->addWidget(m_timerLabel);

	mainLayout->addLayout(topLayout);

	// Инициализация таймера
	m_gameTimer = new QTimer(this);
	connect(m_gameTimer, &QTimer::timeout, this, &GameWindow::updateTimer);

	QGridLayout* gridLayout = new QGridLayout();
	gridLayout->setSpacing(1);

	m_buttons.resize(m_rows);
	for (int i = 0; i < m_rows; ++i)
	{
		m_buttons[i].resize(m_cols);
		for (int j = 0; j < m_cols; ++j)
		{
			QPushButton* button = new QPushButton(this);
			button->setFixedSize(48, 48);
			button->setProperty("row", i);
			button->setProperty("col", j);
			connectButton(button);
			gridLayout->addWidget(button, i, j);
			m_buttons[i][j] = button;
		}
	}

	mainLayout->addLayout(gridLayout);
	setLayout(mainLayout);
}

void GameWindow::connectButton(QPushButton* btn)
{
	connect(btn, &QPushButton::clicked, this, &GameWindow::onCellClicked);
	btn->installEventFilter(this);
}

void GameWindow::updateField()
{
	for (int i = 0; i < m_rows; ++i)
	{
		for (int j = 0; j < m_cols; ++j)
		{
			const Cell& cell = m_field.getCell(j, i);
			QPushButton* btn = m_buttons[i][j];
			if (cell.isOpened())
			{
				if (cell.isMine())
				{
					btn->setText("💣");
					btn->setStyleSheet("background-color: red; font-size: 32px;");
				}
				else
				{
					int minesAround = cell.minesAround();
					if (minesAround > 0)
					{
						QString color;
						switch (minesAround)
						{
						case 1:
							color = "#0000FF";
							break;
						case 2:
							color = "#008000";
							break;
						case 3:
							color = "#FF0000";
							break;
						case 4:
							color = "#000080";
							break;
						case 5:
							color = "#800000";
							break;
						case 6:
							color = "#008080";
							break;
						case 7:
							color = "#000000";
							break;
						case 8:
							color = "#808080";
							break;
						default:
							color = "#000000";
						}
						btn->setText(QString::number(minesAround));
						btn->setStyleSheet(
							QString("background-color: #e0e0e0; color: %1; font-weight: bold; font-size: 32px;").arg(color));
					}
					else
					{
						btn->setText("");
						btn->setStyleSheet("background-color: #e0e0e0;");
					}
				}
			}
			else if (cell.isFlagged())
			{
				btn->setText("🚩");
				btn->setStyleSheet("background-color: yellow; font-size: 32px;");
			}
			else if (!cell.isOpened() && !cell.isFlagged() && m_field.isDebugMode() && cell.isMine())
			{
				btn->setText("💣");
				btn->setStyleSheet("background-color: gray; font-size: 28px;");
			}
			else
			{
				btn->setText("");
				btn->setStyleSheet("background-color: #c0c0c0;");
			}
		}
	}
}

void GameWindow::updateTimer()
{
	if (m_field.isReverseTimer())
	{
		if (m_seconds > 0)
		{
			m_seconds--;
			m_timerLabel->setText(QString("⏱: %1").arg(m_seconds));
		}
		else
		{
			m_gameTimer->stop();
			m_field.openAllMines();
			updateField();
			QMessageBox::information(this, "Game Over", "Time's up!");
		}
	}
	else
	{
		m_seconds++;
		m_timerLabel->setText(QString("⏱: %1").arg(m_seconds));
	}
}

void GameWindow::updateMinesCounter()
{
	int remainingMines = m_field.getMinesCount() - m_field.getFlagsCount();
	m_minesLabel->setText(QString("💣: %1").arg(remainingMines));
}

bool GameWindow::eventFilter(QObject* obj, QEvent* event)
{
	QPushButton* btn = qobject_cast< QPushButton* >(obj);
	if (!btn)
		return QWidget::eventFilter(obj, event);

	if (event->type() == QEvent::MouseButtonPress)
	{
		QMouseEvent* mouseEvent = static_cast< QMouseEvent* >(event);

		// Находим координаты кнопки в сетке
		int row = btn->property("row").toInt();
		int col = btn->property("col").toInt();

		// Проверяем, что координаты корректны
		if (row < 0 || row >= m_rows || col < 0 || col >= m_cols)
		{
			return true;
		}

		if (mouseEvent->button() == Qt::RightButton)
		{
			if (!m_field.getCell(col, row).isOpened())
			{
				if (!m_gameTimer->isActive())
					m_gameTimer->start(1000);
				m_field.toggleFlag(col, row);
				updateMinesCounter();
				updateField();
			}
			return true;
		}
		else if (mouseEvent->button() == Qt::LeftButton)
		{
			if (!m_field.getCell(col, row).isOpened() && !m_field.getCell(col, row).isFlagged())
			{
				if (!m_gameTimer->isActive())
					m_gameTimer->start(1000);
				m_field.openCell(col, row);
				updateField();

				if (m_field.isLose())
				{
					m_gameTimer->stop();
					QMessageBox::information(this, "Game Over", "Вы проиграли!");
					// Раскрываем все мины
					for (int y = 0; y < m_rows; ++y)
					{
						for (int x = 0; x < m_cols; ++x)
						{
							const Cell& cell = m_field.getCell(x, y);
							QPushButton* btn = m_buttons[y][x];
							if (cell.isMine())
							{
								btn->setText("💣");
								btn->setStyleSheet("background-color: red; font-size: 32px;");
							}
							else if (cell.isFlagged() && !cell.isMine())
							{
								btn->setText("❌");
								btn->setStyleSheet("background-color: pink;");
							}
							btn->setEnabled(false);
						}
					}
				}
				else if (m_field.isWin())
				{
					m_gameTimer->stop();
					QMessageBox::information(this, "Поздравляем!", "Вы победили!");
					// Делаем поле неактивным
					for (int y = 0; y < m_rows; ++y)
					{
						for (int x = 0; x < m_cols; ++x)
						{
							m_buttons[y][x]->setEnabled(false);
						}
					}
				}
			}
			return true;
		}
		else if (mouseEvent->button() == Qt::MiddleButton)
		{
			// Обработка СКМ
			const Cell& cell = m_field.getCell(col, row);
			if (cell.isOpened() && cell.minesAround() > 0)
			{
				int flagsAround = 0;
				// Подсчитываем количество флагов вокруг
				for (int dy = -1; dy <= 1; ++dy)
				{
					for (int dx = -1; dx <= 1; ++dx)
					{
						if (dx == 0 && dy == 0)
							continue;
						int newRow = row + dy;
						int newCol = col + dx;
						if (newRow >= 0 && newRow < m_rows && newCol >= 0 && newCol < m_cols)
						{
							if (m_field.getCell(newCol, newRow).isFlagged())
							{
								flagsAround++;
							}
						}
					}
				}

				// Если количество флагов равно количеству мин вокруг
				if (flagsAround == cell.minesAround())
				{
					// Открываем все закрытые клетки вокруг
					for (int dy = -1; dy <= 1; ++dy)
					{
						for (int dx = -1; dx <= 1; ++dx)
						{
							if (dx == 0 && dy == 0)
								continue;
							int newRow = row + dy;
							int newCol = col + dx;
							if (newRow >= 0 && newRow < m_rows && newCol >= 0 && newCol < m_cols)
							{
								const Cell& neighborCell = m_field.getCell(newCol, newRow);
								if (!neighborCell.isOpened() && !neighborCell.isFlagged())
								{
									m_field.openCell(newCol, newRow);
								}
							}
						}
					}
					updateField();

					// Проверяем условия победы/поражения
					if (m_field.isLose())
					{
						m_gameTimer->stop();
						QMessageBox::information(this, "Game Over", "Вы проиграли!");
						// Раскрываем все мины
						for (int y = 0; y < m_rows; ++y)
						{
							for (int x = 0; x < m_cols; ++x)
							{
								const Cell& cell = m_field.getCell(x, y);
								QPushButton* btn = m_buttons[y][x];
								if (cell.isMine())
								{
									btn->setText("💣");
									btn->setStyleSheet("background-color: red;");
								}
								else if (cell.isFlagged() && !cell.isMine())
								{
									btn->setText("❌");
									btn->setStyleSheet("background-color: pink;");
								}
								btn->setEnabled(false);
							}
						}
					}
					else if (m_field.isWin())
					{
						m_gameTimer->stop();
						QMessageBox::information(this, "Поздравляем!", "Вы победили!");
						// Делаем поле неактивным
						for (int y = 0; y < m_rows; ++y)
						{
							for (int x = 0; x < m_cols; ++x)
							{
								m_buttons[y][x]->setEnabled(false);
							}
						}
					}
				}
				else
				{
					// Подсвечиваем неоткрытые клетки
					for (int dy = -1; dy <= 1; ++dy)
					{
						for (int dx = -1; dx <= 1; ++dx)
						{
							if (dx == 0 && dy == 0)
								continue;
							int newRow = row + dy;
							int newCol = col + dx;
							if (newRow >= 0 && newRow < m_rows && newCol >= 0 && newCol < m_cols)
							{
								const Cell& neighborCell = m_field.getCell(newCol, newRow);
								if (!neighborCell.isOpened() && !neighborCell.isFlagged())
								{
									m_buttons[newRow][newCol]->setStyleSheet("background-color: #a0a0a0;");
								}
							}
						}
					}
				}
			}
			return true;
		}
	}
	return QWidget::eventFilter(obj, event);
}

void GameWindow::mousePressEvent(QMouseEvent* event)
{
	QWidget::mousePressEvent(event);
}

void GameWindow::changeDifficulty()
{
	DifficultyDialog dialog(this);
	if (dialog.exec() == QDialog::Accepted)
	{
		m_currentSettings = dialog.getSelectedSettings();
		initField(m_currentSettings);
	}
}

void GameWindow::resizeField(int rows, int cols)
{
	try
	{
		// Удаляем старые кнопки
		for (auto& row : m_buttons)
		{
			for (auto btn : row)
			{
				delete btn;
			}
		}
		m_buttons.clear();

		// Создаем новые кнопки
		m_buttons.resize(rows);
		for (int i = 0; i < rows; ++i)
		{
			m_buttons[i].resize(cols);
			for (int j = 0; j < cols; ++j)
			{
				QPushButton* button = new QPushButton(this);
				button->setFixedSize(48, 48);
				button->setProperty("row", i);
				button->setProperty("col", j);
				connectButton(button);
				m_buttons[i][j] = button;
			}
		}

		// Обновляем сетку
		updateGrid();

		// Обновляем размер окна
		adjustSize();

	} catch (const std::exception& e)
	{
		QMessageBox::critical(this, "Ошибка", QString("Произошла ошибка при изменении размера поля: %1").arg(e.what()));
	} catch (...)
	{
		QMessageBox::critical(this, "Ошибка", "Произошла неизвестная ошибка при изменении размера поля");
	}
}

void GameWindow::updateGrid()
{
	// Удаляем старый layout если он есть
	if (layout())
	{
		delete layout();
	}

	// Создаем новый layout
	QVBoxLayout* mainLayout = new QVBoxLayout(this);
	mainLayout->setSpacing(0);
	mainLayout->setContentsMargins(0, 0, 0, 0);

	// Добавляем меню
	mainLayout->setMenuBar(m_menuBar);

	// Создаем верхнюю панель для счетчиков
	QHBoxLayout* topPanel = new QHBoxLayout();
	topPanel->setSpacing(0);
	topPanel->setContentsMargins(5, 5, 5, 5);

	// Создаем и настраиваем счетчик мин
	m_minesLabel = new QLabel("💣 " + QString::number(m_currentSettings.mines));
	m_minesLabel->setStyleSheet("QLabel { font-size: 24px; font-weight: bold; padding: 5px; }");
	m_minesLabel->setMinimumWidth(120);
	m_minesLabel->setAlignment(Qt::AlignCenter);
	topPanel->addWidget(m_minesLabel);

	topPanel->addStretch();

	// Создаем и настраиваем таймер
	m_timerLabel = new QLabel("⏱ 0");
	m_timerLabel->setStyleSheet("QLabel { font-size: 24px; font-weight: bold; padding: 5px; }");
	m_timerLabel->setMinimumWidth(120);
	m_timerLabel->setAlignment(Qt::AlignCenter);
	topPanel->addWidget(m_timerLabel);

	mainLayout->addLayout(topPanel);

	// Создаем сетку для кнопок
	QGridLayout* gridLayout = new QGridLayout();
	gridLayout->setSpacing(0);
	gridLayout->setContentsMargins(5, 5, 5, 5);

	// Размещаем кнопки в сетке
	for (int i = 0; i < m_rows; ++i)
	{
		for (int j = 0; j < m_cols; ++j)
		{
			QPushButton* btn = m_buttons[i][j];
			// Убеждаемся, что свойства установлены правильно
			btn->setProperty("row", i);
			btn->setProperty("col", j);
			gridLayout->addWidget(btn, i, j);
		}
	}

	mainLayout->addLayout(gridLayout);
	setLayout(mainLayout);
}

void GameWindow::onCellClicked()
{
	QPushButton* btn = qobject_cast< QPushButton* >(sender());
	if (!btn)
		return;

	int row = btn->property("row").toInt();
	int col = btn->property("col").toInt();

	// Проверяем валидность координат
	if (row < 0 || row >= m_rows || col < 0 || col >= m_cols)
	{
		return;
	}

	if (!m_gameTimer->isActive())
	{
		m_gameTimer->start(1000);
	}

	try
	{
		m_field.openCell(col, row);
		updateField();

		if (m_field.isLose())
		{
			m_gameTimer->stop();
			QMessageBox::information(this, "Game Over", "Вы проиграли!");
			// Раскрываем все мины
			for (int y = 0; y < m_rows; ++y)
			{
				for (int x = 0; x < m_cols; ++x)
				{
					const Cell& cell = m_field.getCell(x, y);
					QPushButton* btn = m_buttons[y][x];
					if (cell.isMine())
					{
						btn->setText("💣");
						btn->setStyleSheet("background-color: red; font-size: 32px;");
					}
					else if (cell.isFlagged() && !cell.isMine())
					{
						btn->setText("❌");
						btn->setStyleSheet("background-color: pink;");
					}
					btn->setEnabled(false);
				}
			}
		}
		else if (m_field.isWin())
		{
			m_gameTimer->stop();
			QMessageBox::information(this, "Поздравляем!", "Вы победили!");
			// Делаем поле неактивным
			for (int y = 0; y < m_rows; ++y)
			{
				for (int x = 0; x < m_cols; ++x)
				{
					m_buttons[y][x]->setEnabled(false);
				}
			}
		}
	} catch (const std::exception& e)
	{
		QMessageBox::critical(this, "Ошибка", QString("Произошла ошибка: %1").arg(e.what()));
	} catch (...)
	{
		QMessageBox::critical(this, "Ошибка", "Произошла неизвестная ошибка");
	}
}

void GameWindow::onCellRightClicked()
{
	QPushButton* btn = qobject_cast< QPushButton* >(sender());
	if (!btn)
		return;

	int row = btn->property("row").toInt();
	int col = btn->property("col").toInt();

	if (!m_field.getCell(col, row).isOpened())
	{
		if (!m_gameTimer->isActive())
			m_gameTimer->start(1000);
		m_field.toggleFlag(col, row);
		updateMinesCounter();
		updateField();
	}
}

void GameWindow::keyPressEvent(QKeyEvent* event)
{
	if (event->key() == Qt::Key_N && event->modifiers() == Qt::ControlModifier)
	{
		newGame();
		event->accept();
	}
	else if (event->key() == Qt::Key_Q && event->modifiers() == Qt::ControlModifier)
	{
		close();
		event->accept();
	}
	else
	{
		QWidget::keyPressEvent(event);
	}
}

void GameWindow::saveGame()
{
	QString filename = QFileDialog::getSaveFileName(this, "Сохранить игру", "", "Файлы сохранения (*.sav);;Все файлы (*.*)");

	if (!filename.isEmpty())
	{
		saveGameToFile(filename);
	}
}

void GameWindow::loadGame()
{
	QString filename = QFileDialog::getOpenFileName(this, "Загрузить игру", "", "Файлы сохранения (*.sav);;Все файлы (*.*)");

	if (!filename.isEmpty())
	{
		loadGameFromFile(filename);
	}
}

void GameWindow::quickSave()
{
	if (m_quickSaveFile.isEmpty())
	{
		m_quickSaveFile = QCoreApplication::applicationDirPath() + "/quicksave.sav";
	}
	saveGameToFile(m_quickSaveFile);
	QMessageBox::information(this, "Быстрое сохранение", "Игра сохранена");
}

void GameWindow::quickLoad()
{
	if (m_quickSaveFile.isEmpty())
	{
		m_quickSaveFile = QCoreApplication::applicationDirPath() + "/quicksave.sav";
	}
	if (loadGameFromFile(m_quickSaveFile))
	{
		QMessageBox::information(this, "Быстрая загрузка", "Игра загружена");
	}
	else
	{
		QMessageBox::warning(this, "Быстрая загрузка", "Нет сохраненной игры");
	}
}

void GameWindow::saveGameToFile(const QString& filename)
{
	QFile file(filename);
	if (!file.open(QIODevice::WriteOnly))
	{
		QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для сохранения");
		return;
	}

	QDataStream out(&file);
	out.setVersion(QDataStream::Qt_5_12);

	// Сохраняем настройки сложности
	out << m_currentSettings.width << m_currentSettings.height << m_currentSettings.mines;

	// Сохраняем состояние поля
	out << m_rows << m_cols;
	for (int i = 0; i < m_rows; ++i)
	{
		for (int j = 0; j < m_cols; ++j)
		{
			const Cell& cell = m_field.getCell(j, i);
			out << cell.isMine() << cell.isOpened() << cell.isFlagged() << cell.minesAround();
		}
	}

	// Сохраняем время
	out << m_seconds;

	file.close();
}

bool GameWindow::loadGameFromFile(const QString& filename)
{
	QFile file(filename);
	if (!file.open(QIODevice::ReadOnly))
	{
		QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для загрузки");
		return false;
	}

	QDataStream in(&file);
	in.setVersion(QDataStream::Qt_5_12);

	// Загружаем настройки сложности
	int width, height, mines;
	in >> width >> height >> mines;

	// Загружаем состояние поля
	int rows, cols;
	in >> rows >> cols;

	// Создаем новое поле с загруженными размерами
	DifficultySettings diffSettings;
	diffSettings.width = width;
	diffSettings.height = height;
	diffSettings.mines = mines;

	// Сохраняем текущее состояние таймера
	bool wasTimerActive = m_gameTimer->isActive();

	// Инициализируем поле без генерации нового
	initField(diffSettings, false);

	// Загружаем состояние клеток
	for (int i = 0; i < rows; ++i)
	{
		for (int j = 0; j < cols; ++j)
		{
			bool isMine, isOpened, isFlagged;
			int minesAround;
			in >> isMine >> isOpened >> isFlagged >> minesAround;
			Cell& cell = m_field.getCell(j, i);
			cell.setMine(isMine);
			cell.setOpened(isOpened);
			cell.setFlagged(isFlagged);
			cell.setMinesAround(minesAround);
		}
	}

	// Пересчитываем количество мин
	int realMines = 0;
	for (int i = 0; i < m_rows; ++i)
		for (int j = 0; j < m_cols; ++j)
			if (m_field.getCell(j, i).isMine())
				realMines++;
	m_currentSettings.mines = realMines;
	updateMinesCounter();
	m_reverseTimerAction->setChecked(m_field.isReverseTimer());

	// Загружаем время
	in >> m_seconds;
	m_timerLabel->setText(QString("⏱: %1").arg(m_seconds));

	// Восстанавливаем состояние таймера
	if (wasTimerActive)
	{
		m_gameTimer->start(1000);
	}

	// Обновляем отображение
	updateField();
	updateMinesCounter();

	file.close();

	// Везде после initField(...), loadGameFromFile(...), autoLoad(...), newGame(), changeDifficulty() добавляю:
	QStringList args = QCoreApplication::arguments();
	if (!args.contains("-dbg"))
	{
		m_field.setDebugMode(false);
	}

	return true;
}

void GameWindow::closeEvent(QCloseEvent* event)
{
	// Автосохранение при закрытии
	autoSave();
	event->accept();
}

void GameWindow::autoSave()
{
	QSettings settings(QCoreApplication::applicationDirPath() + "/autosave.ini", QSettings::IniFormat);

	// Сохраняем настройки сложности
	settings.setValue("width", m_currentSettings.width);
	settings.setValue("height", m_currentSettings.height);
	settings.setValue("mines", m_currentSettings.mines);

	// Сохраняем состояние поля
	settings.setValue("rows", m_rows);
	settings.setValue("cols", m_cols);

	// Сохраняем состояние клеток
	for (int i = 0; i < m_rows; ++i)
	{
		for (int j = 0; j < m_cols; ++j)
		{
			const Cell& cell = m_field.getCell(j, i);
			QString key = QString("cell_%1_%2").arg(i).arg(j);
			settings.setValue(key + "_mine", cell.isMine());
			settings.setValue(key + "_opened", cell.isOpened());
			settings.setValue(key + "_flagged", cell.isFlagged());
			settings.setValue(key + "_minesAround", cell.minesAround());
		}
	}

	// Сохраняем состояние обратного таймера
	settings.setValue("reverseTimer", m_field.isReverseTimer());

	// Сохраняем время и состояние таймера только если игра не проиграна
	if (!m_field.isLose())
	{
		settings.setValue("seconds", m_seconds);
		settings.setValue("timerActive", m_gameTimer->isActive());
	}
	else
	{
		settings.setValue("seconds", 0);
		settings.setValue("timerActive", false);
	}
}

void GameWindow::autoLoad()
{
	QSettings settings(QCoreApplication::applicationDirPath() + "/autosave.ini", QSettings::IniFormat);

	// Проверяем, есть ли сохранение
	if (!settings.contains("width"))
	{
		return;
	}

	// Загружаем настройки сложности
	int width = settings.value("width").toInt();
	int height = settings.value("height").toInt();
	int mines = settings.value("mines").toInt();

	// Проверяем корректность загруженных данных
	if (width <= 0 || height <= 0 || mines <= 0 || mines >= width * height)
	{
		// Если данные некорректны, создаем новую игру
		initField(m_currentSettings);
		return;
	}

	// Создаем новое поле с загруженными размерами
	DifficultySettings diffSettings;
	diffSettings.width = width;
	diffSettings.height = height;
	diffSettings.mines = mines;

	// Инициализируем поле без генерации нового
	initField(diffSettings, false);

	// Загружаем состояние клеток
	int loadedMines = 0;
	int flagsCount = 0;
	for (int i = 0; i < m_rows; ++i)
	{
		for (int j = 0; j < m_cols; ++j)
		{
			QString key = QString("cell_%1_%2").arg(i).arg(j);
			bool isMine = settings.value(key + "_mine").toBool();
			bool isOpened = settings.value(key + "_opened").toBool();
			bool isFlagged = settings.value(key + "_flagged").toBool();
			int minesAround = settings.value(key + "_minesAround").toInt();
			Cell& cell = m_field.getCell(j, i);
			cell.setMine(isMine);
			cell.setOpened(isOpened);
			cell.setFlagged(isFlagged);
			cell.setMinesAround(minesAround);
			if (isMine)
				loadedMines++;
			if (isFlagged)
				flagsCount++;
		}
	}

	// Проверяем, что количество загруженных мин соответствует настройкам
	if (loadedMines != mines)
	{
		// Если количество мин не совпадает, создаем новую игру
		initField(m_currentSettings);
		return;
	}

	// Устанавливаем количество мин и флагов в поле
	m_field.setMinesCount(loadedMines);
	m_field.setFlagsCount(flagsCount);

	// Обновляем счетчик мин
	updateMinesCounter();

	// Загружаем состояние обратного таймера
	bool isReverseTimer = settings.value("reverseTimer", false).toBool();
	m_field.setReverseTimer(isReverseTimer);
	m_reverseTimerAction->setChecked(isReverseTimer);

	// Загружаем время
	m_seconds = settings.value("seconds", 0).toInt();
	m_timerLabel->setText(QString("⏱: %1").arg(m_seconds));

	// Запускаем таймер только если игра не проиграна
	if (!m_field.isLose())
	{
		bool wasTimerActive = settings.value("timerActive", false).toBool();
		if (wasTimerActive)
		{
			m_gameTimer->start(1000);
		}
		else
		{
			m_gameTimer->stop();
		}
	}
	else
	{
		m_gameTimer->stop();
	}

	// Обновляем отображение
	updateField();

	// Проверяем режим отладки
	QStringList args = QCoreApplication::arguments();
	if (!args.contains("-dbg"))
	{
		m_field.setDebugMode(false);
	}
}

void GameWindow::toggleReverseTimer()
{
	if (m_field.isReverseTimer())
	{
		// Выключаем обратный таймер
		m_field.setReverseTimer(false);
		m_seconds = 0;
	}
	else
	{
		// Включаем обратный таймер
		m_field.setReverseTimer(true);
		m_seconds = 999;
	}
	m_timerLabel->setText(QString("⏱: %1").arg(m_seconds));
	m_gameTimer->stop();
}

void GameWindow::checkWinCondition()
{
	if (m_field.isWin())
	{
		m_gameTimer->stop();
		QMessageBox::information(this, "Поздравляем!", "Вы победили!");
		// Делаем поле неактивным
		for (int y = 0; y < m_rows; ++y)
		{
			for (int x = 0; x < m_cols; ++x)
			{
				m_buttons[y][x]->setEnabled(false);
			}
		}
	}
}

void GameWindow::updateMinesLabel()
{
	int remainingMines = m_field.getMinesCount() - m_field.getFlagsCount();
	m_minesLabel->setText(QString("💣: %1").arg(remainingMines));
}
