#ifndef LINKED_QUEUE_
#define LINKED_QUEUE_

#include "Node.h"
#include "QueueADT.h"
#include <iostream>
using namespace std;

template <typename T>
class LinkedQueue : public QueueADT<T>
{
protected:
	Node<T>* backPtr;
	Node<T>* frontPtr;
	int      count;

public:

	LinkedQueue()
	{
		backPtr  = nullptr;
		frontPtr = nullptr;
		count    = 0;
	}

	bool isEmpty() const
	{
		return (frontPtr == nullptr);
	}

	bool enqueue(const T& newEntry)
	{
		Node<T>* newNodePtr = new Node<T>(newEntry);
		if (isEmpty())
			frontPtr = newNodePtr;
		else
			backPtr->setNext(newNodePtr);
		backPtr = newNodePtr;
		count++;
		return true;
	}

	bool dequeue(T& frntEntry)
	{
		if (isEmpty()) return false;
		Node<T>* nodeToDeletePtr = frontPtr;
		frntEntry = frontPtr->getItem();
		frontPtr  = frontPtr->getNext();
		if (nodeToDeletePtr == backPtr)
			backPtr = nullptr;
		delete nodeToDeletePtr;
		count--;
		return true;
	}

	bool peek(T& frntEntry) const
	{
		if (isEmpty()) return false;
		frntEntry = frontPtr->getItem();
		return true;
	}

	int GetCount() const
	{
		return count;
	}

	// prints full object info for each item
	void Print() const
	{
		Node<T>* current = frontPtr;
		while (current != nullptr)
		{
			cout << *(current->getItem()) << endl;
			current = current->getNext();
		}
	}

	
	void PrintIDs() const
	{
		Node<T>* current = frontPtr;
		bool first = true;
		while (current != nullptr)
		{
			if (!first) cout << ", ";
			cout << current->getItem()->getID();
			first   = false;
			current = current->getNext();
		}
	}

	LinkedQueue(const LinkedQueue<T>& LQ)
	{
		frontPtr = backPtr = nullptr;
		count = 0;
		Node<T>* NodePtr = LQ.frontPtr;
		while (NodePtr)
		{
			enqueue(NodePtr->getItem());
			NodePtr = NodePtr->getNext();
		}
	}

	~LinkedQueue()
	{
		T temp;
		while (dequeue(temp));
	}
};

#endif
