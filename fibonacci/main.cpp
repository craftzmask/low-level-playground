#include <conio.h>
#include <fstream>

namespace chili
{
	void printFixed(const char* s, int w)
	{
		int n = 0;
		for (; *s != 0 && n < w; s++)
		{
			_putch(*s);
			n++;
		}

		for (; n < w; n++)
		{
			_putch(' ');
		}
	}

	void print(const char* s)
	{
		for (; *s != 0; s++)
		{
			_putch(*s);
		}
	}

	void read(char* buf, int maxSize)
	{
		char* const pStart = buf;
		const char* const pEnd = buf + maxSize;
		// 13 = Enter key
		for (char c = _getch(); (c != 13) && (buf + 1 < pEnd); c = _getch())
		{
			if (c == '\b')
			{
				if (buf - 1 >= pStart)
				{
					print("\b \b");
					buf--;
				}
			}
			else
			{
				_putch(c);
				*buf = c;
				buf++;
			}
		}

		*buf = 0;
	}

	int str2int(const char* s)
	{
		// find the first valid number char
		const char* p = s;
		for (; *p >= '0' && *p <= '9'; p++);
		p--;

		int num = 0;
		for (; s <= p; s++)
		{
			num = num * 10 + (*s - '0');
		}

		return num;
	}

	void strrev(char* pl)
	{
		char* pr = pl;
		for (; *pr != 0; pr++);
		pr--;

		for (; pl < pr; pl++, pr--)
		{
			const int temp = *pl;
			*pl = *pr;
			*pr = temp;
		}
	}

	void int2str(char* buf, int maxSize, int value)
	{
		char* const pStart = buf;
		const char* const pEnd = pStart + maxSize;
		for (;(buf + 1 < pEnd) && value > 0; buf++)
		{
			*buf = (value % 10) + '0';
			value = value / 10;
		}
		*buf = 0;

		chili::strrev(pStart);
	}

	void strcpy(const char* src, char* dest, int maxSize)
	{
		const char* const pEnd = dest + maxSize;
		for (; *src != 0 && dest < pEnd; src++, dest++)
		{
			*dest = *src;
		}
		*dest = 0;
	}
}

class Database
{
private:
	class Entry
	{
	public:
		Entry() = default;
		Entry(const char* name, int value)
			:
			value(value)
		{
			chili::strcpy(name, this->name, nameBufferSize);
		}
		void Print() const
		{
			chili::printFixed(name, nameBufferSize - 1);
			_putch('|');
			
			for (int i = 0; i < value; i++)
			{
				_putch('=');
			}

			_putch('\n');
		}
		void Serialize(std::ofstream& out) const
		{
			out.write(name, sizeof(name));
			out.write(reinterpret_cast<const char*>(&value), sizeof(value));
		}
		void Deserialize(std::ifstream& in)
		{
			in.read(name, sizeof(name));
			in.read(reinterpret_cast<char*>(&value), sizeof(value));
		}
	private:
		static constexpr int nameBufferSize = 10;
		char name[nameBufferSize] = { 0 };
		int value;
	};

public:
	void Print() const
	{
		chili::print("\tBeautiful Chart Bitches!\n");
		chili::print("\t------------------------\n\n");
		for (int i = 0; i < currentNumberEntries; i++)
		{
			entries[i].Print();
		}
	}
	void Load(const char* filename)
	{
		std::ifstream in(filename, std::ios::binary);
		
		in.read(reinterpret_cast<char*>(&currentNumberEntries), sizeof(currentNumberEntries));
		for (int i = 0; i < currentNumberEntries; i++)
		{
			entries[i].Deserialize(in);
		}
	}
	void Save(const char* filename) const
	{
		std::ofstream out(filename, std::ios::binary);
		
		out.write(reinterpret_cast<const char*>(&currentNumberEntries), sizeof(currentNumberEntries));
		for (int i = 0; i < currentNumberEntries; i++)
		{
			entries[i].Serialize(out);
		}
	}
	void Add(const char* name, int value)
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

private:
	static constexpr int maxNumberEntries = 10;
	Entry entries[maxNumberEntries];
	int currentNumberEntries = 0;
};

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