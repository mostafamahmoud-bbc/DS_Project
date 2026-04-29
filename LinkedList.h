#pragma once
#ifndef _LINKEDLIST
#define _LINKEDLIST

#include "Node.h"

template <typename T>
class LinkedList
{
private:
	Node<T>* Head;	//Pointer to the head of the list
	//You can add tail pointer too (depending on your problem)
public:


	LinkedList()
	{
		Head = nullptr;
	}

	//List is being desturcted ==> delete all items in the list
	~LinkedList()
	{
		DeleteAll();
	}
	////////////////////////////////////////////////////////////////////////
	/*
	* Function: PrintList.
	* prints the values of all nodes in a linked list.
	*/
	void PrintList()	const
	{
		cout << "\nprinting list contents:\n\n";
		Node<T>* p = Head;

		while (p)
		{
			cout << "[ " << p->getItem() << " ]";
			cout << "--->";
			p = p->getNext();
		}
		cout << "NULL\n";
	}
	////////////////////////////////////////////////////////////////////////
	/*
	* Function: InsertBeg.
	* Creates a new node and adds it to the beginning of a linked list.
	*
	* Parameters:
	*	- data : The value to be stored in the new node.
	*/
	void InsertBeg(const T& data)
	{
		Node<T>* R = new Node<T>(data);
		R->setNext(Head);
		Head = R;

	}
	////////////////////////////////////////////////////////////////////////
	/*
	* Function: DeleteAll.
	* Deletes all nodes of the list.
	*/
	void DeleteAll()
	{
		Node<T>* P = Head;
		while (Head)
		{
			P = Head->getNext();
			delete Head;
			Head = P;
		}
	}



	////////////////     Requirements   ///////////////////
	//
	// Implement the following member functions


	//[1]InsertEnd 
	//inserts a new node at end if the list
	void InsertEnd(const T& data)
	{
		if (Head)
		{
			Node<T>* p = Head;
			while (p->getNext())
			{
				p = p->getNext();
			}
			Node<T>* end = new Node<T>(data);
			p->setNext(end);
		}
		else
		{
			Head = new Node<T>(data);
		}
	}

	//[2]Find 
	//searches for a given value in the list, returns true if found; false otherwise.
	bool Find(int Key)
	{
		Node<T>* p = Head;
		while (p)
		{
			if (p->getItem() == Key)
				return true;
			p = p->getNext();
		}
		return false;
	}

	//[3]CountOccurance
	//returns how many times a certain value appeared in the list
	int CountOccurance(const T& value)
	{
		int counter = 0;
		Node<T>* p = Head;
		while (p)
		{
			if (p->getItem() == value)
				counter++;
			p = p->getNext();
		}
		return counter;
	}

	//[4] DeleteFirst
	//Deletes the first node in the list
	void DeleteFirst()
	{
		if (Head)
		{
			Node<T>* temp = Head;
			Head = Head->getNext();
			delete temp;
			temp = nullptr;
		}
		else
			return;
	}


	//[5] DeleteLast
	//Deletes the last node in the list
	void DeleteLast()
	{
		Node<T>* p = Head;
		Node<T>* prev = p;
		while (p)
		{
			if (p->getNext() == nullptr)
			{
				prev->setNext(nullptr);
				delete p;
				if (prev == Head)
					Head = nullptr;
				return;
			}
			prev = p;
			p = p->getNext();
		}

	}
	void InsertSorted(int a)
	{
		Node<T>* p = Head;
		Node<T>* prev = p;
		while (p)
		{
			if (p->getItem() > a)
			{
				Node<T>* n = new Node<T>(a);
				prev->setNext(n);
				n->setNext(p);
				return;
			}
			prev = p;
			p = p->getNext();
		}
		return;
	}
	//[6] DeleteNode
	//deletes the first node with the given value (if found) and returns true
	//if not found, returns false
	//Note: List is not sorted
	bool DeleteNode(const T& value);
	//[7] DeleteNodes
	//deletes ALL node with the given value (if found) and returns true
	//if not found, returns false
	//Note: List is not sorted
	bool DeleteNodes(const T& value);

	//[8]Merge
	//Merges the current list to another list L by making the last Node in the current list 
	//point to the first Node in list L
	void Merge(const LinkedList& L);

	//[9] Reverse
	//Reverses the linked list (without allocating any new Nodes)
	void Reverse();

};

#endif	

