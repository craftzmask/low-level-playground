#include "Stack.h"

Stack::Stack(const Stack& st)
{
	*this = st;
}

Stack::~Stack()
{
	Node* cur = sentinel;
	while (cur)
	{
		Node* next = cur->next;
		delete cur;
		cur = next;
	}
}

Stack& Stack::operator=(const Stack& st)
{
	size = st.size;

	Node* cur = st.sentinel->next;
	while (cur)
	{
		Push(cur->val);
		cur = cur->next;
	}

	Node* prev = nullptr;
	cur = sentinel->next;
	while (cur)
	{
		Node* next = cur->next;
		cur->next = prev;
		prev = cur;
		cur = next;
	}

	sentinel->next = prev;

	return *this;
}

void Stack::Push(int val)
{
	Node* node = new Node(val);
	node->next = sentinel->next;
	sentinel->next = node;
	size++;
}

int Stack::Pop()
{
	Node* node = sentinel->next;
	if (node == nullptr)
	{
		return -1;
	}

	int val = node->val;
	sentinel->next = node->next;
	delete node;

	size--;

	return val;
}

int Stack::Size() const
{
	return size;
}

bool Stack::Empty() const
{
	return size == 0;
}
