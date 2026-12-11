#pragma once

class Stack
{
private:
	struct Node
	{
		int val;
		Node* next;
	};

public:
	Stack() = default;
	Stack(const Stack& st);
	~Stack();
	Stack& operator=(const Stack& st);
	void Push(int val);
	int Pop();
	int Size() const;
	bool Empty() const;

private:
	int size = 0;
	Node* sentinel = new Node(-1);
};