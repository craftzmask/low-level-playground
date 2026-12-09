#include <conio.h>
#include "Database.h"
#include "Chili.h"

void Database::Print() const
{
	chili::print("\tBeautiful Chart Bitches!\n");
	chili::print("\t------------------------\n\n");
	for (int i = 0; i < currentNumberEntries; i++)
	{
		entries[i].Print();
	}
}

void Database::Load(const char* filename)
{
	std::ifstream in(filename, std::ios::binary);

	in.read(reinterpret_cast<char*>(&currentNumberEntries), sizeof(currentNumberEntries));
	for (int i = 0; i < currentNumberEntries; i++)
	{
		entries[i].Deserialize(in);
	}
}

void Database::Save(const char* filename) const
{
	std::ofstream out(filename, std::ios::binary);

	out.write(reinterpret_cast<const char*>(&currentNumberEntries), sizeof(currentNumberEntries));
	for (int i = 0; i < currentNumberEntries; i++)
	{
		entries[i].Serialize(out);
	}
}

void Database::Add(const char* name, int value)
{
	if (currentNumberEntries < maxNumberEntries)
	{
		entries[currentNumberEntries++] = { name, value };
	}
	else
	{
		chili::print("Database is full\n");
	}
}

Database::Entry::Entry(const char* name, int value)
	:
	value(value)
{
	chili::strcpy(name, this->name, nameBufferSize);
}

void Database::Entry::Print() const
{
	chili::printfixed(name, nameBufferSize - 1);
	_putch('|');

	for (int i = 0; i < value; i++)
	{
		_putch('=');
	}

	_putch('\n');
}

void Database::Entry::Serialize(std::ofstream& out) const
{
	out.write(name, sizeof(name));
	out.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

void Database::Entry::Deserialize(std::ifstream& in)
{
	in.read(name, sizeof(name));
	in.read(reinterpret_cast<char*>(&value), sizeof(value));
}