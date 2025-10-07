#ifndef DIFFICULTYDIALOG_H
#define DIFFICULTYDIALOG_H

#include "difficultysettings.h"

#include <QDialog>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>

class DifficultyDialog : public QDialog
{
	Q_OBJECT

  public:
	explicit DifficultyDialog(QWidget* parent = nullptr);
	DifficultySettings getSelectedSettings() const;

  private slots:
	void onCustomToggled(bool checked);
	void validateCustomSettings();

  private:
	QRadioButton* m_beginnerRadio;
	QRadioButton* m_intermediateRadio;
	QRadioButton* m_expertRadio;
	QRadioButton* m_customRadio;

	QSpinBox* m_widthSpin;
	QSpinBox* m_heightSpin;
	QSpinBox* m_minesSpin;

	QPushButton* m_okButton;
	QPushButton* m_cancelButton;
};

#endif	  // DIFFICULTYDIALOG_H
