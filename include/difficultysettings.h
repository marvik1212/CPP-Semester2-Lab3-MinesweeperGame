#ifndef DIFFICULTYSETTINGS_H
#define DIFFICULTYSETTINGS_H

#include <QString>

struct DifficultySettings
{
	QString name;
	int width;
	int height;
	int mines;

	static DifficultySettings beginner() { return { "Новичок", 9, 9, 10 }; }

	static DifficultySettings intermediate() { return { "Средний", 16, 16, 40 }; }

	static DifficultySettings expert() { return { "Эксперт", 30, 16, 99 }; }

	static DifficultySettings custom(int width, int height, int mines)
	{
		return { "Пользовательский", width, height, mines };
	}

	static DifficultySettings getDefaultSettings()
	{
		return { "Новичок", 9, 9, 10 };	   // Используем те же настройки, что и для новичка
	}
};

#endif	  // DIFFICULTYSETTINGS_H
