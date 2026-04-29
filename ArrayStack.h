#ifndef ARRAY_STACK_
#define ARRAY_STACK_

#include "StackADT.h"
#include <iostream>
using namespace std;

template<typename T>
class ArrayStack : public StackADT<T>
{
	enum { MAX_SIZE = 1000 };
protected:
	T   items[MAX_SIZE];
	int top;
	int count;

public:

	ArrayStack()
	{
		top   = -1;
		count = 0;
	}

	bool isEmpty() const
	{
		return top == -1;
	}

	bool push(const T& newEntry)
	{
		if (top == MAX_SIZE - 1) return false;
		top++;
		items[top] = newEntry;
		count++;
		return true;
	}

	bool pop(T& TopEntry)
	{
		if (isEmpty()) return false;
		TopEntry = items[top];
		top--;
		count--;
		return true;
	}

	bool peek(T& TopEntry) const
	{
		if (isEmpty()) return false;
		TopEntry = items[top];
		return true;
	}

	int GetCount() const
	{
		return count;
	}

	// prints full info top to bottom
	void Print() const
	{
		for (int i = top; i >= 0; i--)
			cout << *(items[i]) << endl;
	}

	// prints only IDs top to bottom (most recently finished first)
	void PrintIDs() const
	{
		bool first = true;
		for (int i = top; i >= 0; i--)
		{
			if (!first) cout << ", ";
			cout << items[i]->getID();
			first = false;
		}
	}
};

#endif
