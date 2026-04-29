#ifndef DERIVED_DS_H
#define DERIVED_DS_H

#include "LinkedQueue.h"
#include "priQueue.h"
#include "order.h"
#include "table.h"
#include <iostream>
using namespace std;


class Pend_OVC : public LinkedQueue<order*>
{
public:

	bool CancelOrder(int id, order*& cancelled)
	{
		if (isEmpty()) return false;

		LinkedQueue<order*> temp;
		order* current;
		bool   found = false;

		while (dequeue(current))
		{
			if (current->getID() == id && !found)
			{
				cancelled = current;
				found     = true;
			}
			else
			{
				temp.enqueue(current);
			}
		}

		order* o;
		while (temp.dequeue(o))
			enqueue(o);

		return found;
	}
};


class RDY_OV : public LinkedQueue<order*>
{
public:

	bool CancelOrder(int id, order*& cancelled)
	{
		if (isEmpty()) return false;

		LinkedQueue<order*> temp;
		order* current;
		bool   found = false;

		while (dequeue(current))
		{
			if (current->getID() == id && !found)
			{
				cancelled = current;
				found     = true;
			}
			else
			{
				temp.enqueue(current);
			}
		}

		order* o;
		while (temp.dequeue(o))
			enqueue(o);

		return found;
	}
};


class Cook_Ords : public priQueue<order*>
{
public:

	bool CancelOrder(int id, order*& cancelled)
	{
		if (isEmpty()) return false;

		priQueue<order*> temp;
		order* current;
		int    pri;
		bool   found = false;

		while (dequeue(current, pri))
		{
			if (current->getID() == id && !found)
			{
				cancelled = current;
				found     = true;
			}
			else
			{
				temp.enqueue(current, pri);
			}
		}

		order* o;
		int    p;
		while (temp.dequeue(o, p))
			enqueue(o, p);

		return found;
	}

	
	void PrintIDs() const
	{
		priNode<order*>* current = head;
		bool first = true;
		while (current != nullptr)
		{
			int pri;
			order* o = current->getItem(pri);
			if (!first) cout << ", ";
			cout << "[" << o->getID() << ", " << o->getAssignedChefID() << "]";
			first   = false;
			current = current->getNext();
		}
	}
};


class InServ_Orders : public priQueue<order*>
{
public:

	
	void PrintIDs() const
	{
		priNode<order*>* current = head;
		bool first = true;
		while (current != nullptr)
		{
			int pri;
			order* o = current->getItem(pri);
			if (!first) cout << ", ";

			string type   = o->getType();
			string prefix = "";

			if (type == "OVC" || type == "OVG" || type == "OVN")
				prefix = "S";   
			else
				prefix = "T";   

			cout << "[" << o->getID() << ", " << prefix << o->getAssignedResourceID() << "]";
			first   = false;
			current = current->getNext();
		}
	}
};


class Fit_Tables : public priQueue<table*>
{
public:

	
	bool getBest(int neededSeats, table*& best)
	{
		if (isEmpty()) return false;

		priQueue<table*> temp;
		table* current;
		int    pri;
		bool   found = false;

		while (dequeue(current, pri))
		{
			if (!found && current->getFreeSeats() >= neededSeats)
			{
				best  = current;
				found = true;
			}
			else
			{
				temp.enqueue(current, pri);
			}
		}

		table* t;
		int    p;
		while (temp.dequeue(t, p))
			enqueue(t, p);

		return found;
	}

	
	void PrintIDs() const
	{
		priNode<table*>* current = head;
		bool first = true;
		while (current != nullptr)
		{
			int pri;
			table* t = current->getItem(pri);
			if (!first) cout << ", ";
			cout << "[T" << t->getID() << ", " << t->getCapacity() << ", " << t->getFreeSeats() << "]";
			first   = false;
			current = current->getNext();
		}
	}
};

#endif
