#pragma once

class DynamicIntArray
{
public:
	DynamicIntArray(int size)
		:
		size(size),
		pArray(new int[size])
	{
	}

	DynamicIntArray(const DynamicIntArray& source)
	{
		*this = source;
	}

	~DynamicIntArray()
	{
		delete pArray;
		pArray = nullptr;
	}

	DynamicIntArray& operator=(const DynamicIntArray& source)
	{
		// delete currently owned memory (if any)
		delete pArray;
		pArray = nullptr;

		// allocate new array of same size as source array and set size to source's size
		size = source.size;
		pArray = new int[size];

		// copy values from source array to our new array
		for (int i = 0; i < size; i++)
		{
			(*this)[i] = source[i];
		}
		return *this;
	}

	int& operator[](int index)
	{
		return pArray[index];
	}

	const int& operator[](int index) const
	{
		return pArray[index];
	}

private:
	int size;
	int* pArray;
};