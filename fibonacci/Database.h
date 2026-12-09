#pragma once
#include <fstream>

class Database
{
private:
	class Entry
	{
	public:
		Entry() = default;
		Entry(const char* name, int value);
		void Print() const;
		void Serialize(std::ofstream& out) const;
		void Deserialize(std::ifstream& in);
	private:
		static constexpr int nameBufferSize = 10;
		char name[nameBufferSize] = { 0 };
		int value;
	};

public:
	void Print() const;
	void Load(const char* filename);
	void Save(const char* filename) const;
	void Add(const char* name, int value);

private:
	static constexpr int maxNumberEntries = 10;
	Entry entries[maxNumberEntries];
	int currentNumberEntries = 0;
};