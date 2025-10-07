#include "difficultydialog.h"

#include <QDialogButtonBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

DifficultyDialog::DifficultyDialog(QWidget* parent) : QDialog(parent)
{
	setWindowTitle("Выбор сложности");

	QVBoxLayout* mainLayout = new QVBoxLayout(this);

	// Группа с предустановленными уровнями
	QGroupBox* presetGroup = new QGroupBox("Уровень сложности", this);
	QVBoxLayout* presetLayout = new QVBoxLayout(presetGroup);

	m_beginnerRadio = new QRadioButton("Новичок (9x9, 10 мин)", this);
	m_intermediateRadio = new QRadioButton("Средний (16x16, 40 мин)", this);
	m_expertRadio = new QRadioButton("Эксперт (30x16, 99 мин)", this);
	m_customRadio = new QRadioButton("Пользовательский", this);

	presetLayout->addWidget(m_beginnerRadio);
	presetLayout->addWidget(m_intermediateRadio);
	presetLayout->addWidget(m_expertRadio);
	presetLayout->addWidget(m_customRadio);

	// Группа с пользовательскими настройками
	QGroupBox* customGroup = new QGroupBox("Пользовательские настройки", this);
	QGridLayout* customLayout = new QGridLayout(customGroup);

	customLayout->addWidget(new QLabel("Ширина:"), 0, 0);
	m_widthSpin = new QSpinBox(this);
	m_widthSpin->setRange(9, 30);
	m_widthSpin->setValue(9);
	customLayout->addWidget(m_widthSpin, 0, 1);

	customLayout->addWidget(new QLabel("Высота:"), 1, 0);
	m_heightSpin = new QSpinBox(this);
	m_heightSpin->setRange(9, 24);
	m_heightSpin->setValue(9);
	customLayout->addWidget(m_heightSpin, 1, 1);

	customLayout->addWidget(new QLabel("Мины:"), 2, 0);
	m_minesSpin = new QSpinBox(this);
	m_minesSpin->setRange(1, 99);
	m_minesSpin->setValue(10);
	customLayout->addWidget(m_minesSpin, 2, 1);

	// Кнопки
	QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, this);

	m_okButton = buttonBox->button(QDialogButtonBox::Ok);
	m_cancelButton = buttonBox->button(QDialogButtonBox::Cancel);

	// Добавляем все в главный layout
	mainLayout->addWidget(presetGroup);
	mainLayout->addWidget(customGroup);
	mainLayout->addWidget(buttonBox);

	// Соединяем сигналы
	connect(m_customRadio, &QRadioButton::toggled, this, &DifficultyDialog::onCustomToggled);
	connect(m_widthSpin, QOverload< int >::of(&QSpinBox::valueChanged), this, &DifficultyDialog::validateCustomSettings);
	connect(m_heightSpin, QOverload< int >::of(&QSpinBox::valueChanged), this, &DifficultyDialog::validateCustomSettings);
	connect(m_minesSpin, QOverload< int >::of(&QSpinBox::valueChanged), this, &DifficultyDialog::validateCustomSettings);
	connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
	connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

	// Устанавливаем начальное состояние
	m_beginnerRadio->setChecked(true);
	customGroup->setEnabled(false);
}

void DifficultyDialog::onCustomToggled(bool checked)
{
	QGroupBox* customGroup = qobject_cast< QGroupBox* >(m_widthSpin->parent());
	if (customGroup)
	{
		customGroup->setEnabled(checked);
	}
}

void DifficultyDialog::validateCustomSettings()
{
	int maxMines = (m_widthSpin->value() * m_heightSpin->value()) - 1;
	m_minesSpin->setMaximum(maxMines);

	if (m_minesSpin->value() > maxMines)
	{
		m_minesSpin->setValue(maxMines);
	}
}

DifficultySettings DifficultyDialog::getSelectedSettings() const
{
	if (m_beginnerRadio->isChecked())
	{
		return DifficultySettings::beginner();
	}
	else if (m_intermediateRadio->isChecked())
	{
		return DifficultySettings::intermediate();
	}
	else if (m_expertRadio->isChecked())
	{
		return DifficultySettings::expert();
	}
	else
	{
		return DifficultySettings::custom(m_widthSpin->value(), m_heightSpin->value(), m_minesSpin->value());
	}
}
