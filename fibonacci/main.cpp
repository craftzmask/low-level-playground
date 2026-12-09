#pragma once
#include <conio.h>
#include "Database.h"
#include "Chili.h"

void doDB()
{
	const int maxSize = 69;
	char filename[maxSize] = { 0 };
	char name[maxSize] = { 0 };
	char value[maxSize] = { 0 };

	Database db;

	char choice;
	do
	{
		chili::print("(l)oad (s)ave (a)dd (q)uit or (p)rint?\n");
		choice = _getch();

		if (choice == 'l')
		{
			chili::print("Enter file name: ");
			chili::read(filename, maxSize);
			db.Load(filename);
		}
		else if (choice == 's')
		{
			chili::print("Enter file name: ");
			chili::read(filename, maxSize);
			db.Save(filename);
		}
		else if (choice == 'a')
		{
			chili::print("Enter name: ");
			chili::read(name, maxSize);
			_putch('\n');

			chili::print("Enter value: ");
			chili::read(value, maxSize);

			db.Add(name, chili::str2int(value));
		}
		else if (choice == 'p')
		{
			db.Print();
		}
		else if (choice != 'q')
		{
			chili::print("Invalid choice\n");
		}

		chili::print("\n");
	} while (choice != 'q');
}

int main()
{
	return 0;
}