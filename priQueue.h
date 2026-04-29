#pragma once

#include "priNode.h"
#include <iostream>
using namespace std;

template <typename T>
class priQueue
{
protected:
	priNode<T>* head;
	int         count;

public:

	priQueue()
	{
		head  = nullptr;
		count = 0;
	}

	~priQueue()
	{
		T   tmp;
		int p;
		while (dequeue(tmp, p));
	}

	void enqueue(const T& data, int priority)
	{
		priNode<T>* newNode = new priNode<T>(data, priority);

		if (head == nullptr || priority > head->getPri())
		{
			newNode->setNext(head);
			head = newNode;
			count++;
			return;
		}

		priNode<T>* current = head;
		while (current->getNext() && priority <= current->getNext()->getPri())
			current = current->getNext();

		newNode->setNext(current->getNext());
		current->setNext(newNode);
		count++;
	}

	bool dequeue(T& topEntry, int& pri)
	{
		if (isEmpty()) return false;
		topEntry = head->getItem(pri);
		priNode<T>* temp = head;
		head = head->getNext();
		delete temp;
		count--;
		return true;
	}

	bool peek(T& topEntry, int& pri)
	{
		if (isEmpty()) return false;
		topEntry = head->getItem(pri);
		return true;
	}

	bool isEmpty() const
	{
		return head == nullptr;
	}

	int GetCount() const
	{
		return count;
	}

	
	void Print() const
	{
		priNode<T>* current = head;
		while (current != nullptr)
		{
			int pri;
			T item = current->getItem(pri);
			cout << *item << " [Pri: " << pri << "]" << endl;
			current = current->getNext();
		}
	}

	
	void PrintIDs() const
	{
		priNode<T>* current = head;
		bool first = true;
		while (current != nullptr)
		{
			int pri;
			T item = current->getItem(pri);
			if (!first) cout << ", ";
			cout << item->getID();
			first   = false;
			current = current->getNext();
		}
	}
};
