#ifndef RESTAURANT_H
#define RESTAURANT_H

#include "LinkedQueue.h"
#include "ArrayStack.h"
#include "priQueue.h"
#include "DerivedDS.h"
#include "order.h"
#include "chef.h"
#include "scooter.h"
#include "table.h"
#include "action.h"
#include <iostream>
using namespace std;

class Restaurant
{
private:

	
	LinkedQueue<action*>  requestActions;
	LinkedQueue<action*>  cancelActions;

	
	LinkedQueue<order*>   PEND_ODG;
	LinkedQueue<order*>   PEND_ODN;
	LinkedQueue<order*>   PEND_OT;
	LinkedQueue<order*>   PEND_OVN;
	Pend_OVC              PEND_OVC_list;
	priQueue<order*>      PEND_OVG;

	
	LinkedQueue<chef*>    Free_CS;
	LinkedQueue<chef*>    Free_CN;

	
	Cook_Ords             Cooking;

	
	LinkedQueue<order*>   RDY_OT;
	RDY_OV                RDY_OV_list;
	LinkedQueue<order*>   RDY_OD;

	
	InServ_Orders         InServ;

	
	priQueue<scooter*>    Free_Scooters;
	priQueue<scooter*>    Back_Scooters;
	LinkedQueue<scooter*> Maint_Scooters;

	
	Fit_Tables            Free_Tables;
	Fit_Tables            Busy_Sharable;
	Fit_Tables            Busy_NoShare;

	ArrayStack<order*>    Finished;
	LinkedQueue<order*>   Cancelled;

	int currentTime;
	int totalOrders;

public:

	Restaurant()
	{
		currentTime = 0;
		totalOrders = 0;
	}

	
	void addOrder(order* o)
	{
		string type = o->getType();

		if      (type == "ODG") PEND_ODG.enqueue(o);
		else if (type == "ODN") PEND_ODN.enqueue(o);
		else if (type == "OT")  PEND_OT.enqueue(o);
		else if (type == "OVN") PEND_OVN.enqueue(o);
		else if (type == "OVC") PEND_OVC_list.enqueue(o);
		else if (type == "OVG")
		{
			int pri = (int)(o->getPrice() * o->getSize() / (o->getDistance() + 1));
			PEND_OVG.enqueue(o, pri);
		}

		totalOrders++;
	}

	void cancelOrder(int id)
	{
		order* cancelled = nullptr;

		if (PEND_OVC_list.CancelOrder(id, cancelled))
		{
			Cancelled.enqueue(cancelled);
			return;
		}

		if (RDY_OV_list.CancelOrder(id, cancelled))
		{
			Cancelled.enqueue(cancelled);
			return;
		}

		if (Cooking.CancelOrder(id, cancelled))
		{
			Cancelled.enqueue(cancelled);

			
			int chefID = cancelled->getAssignedChefID();
			releaseChefByID(chefID);
			return;
		}
	}

	
	void releaseChefByID(int chefID)
	{
		
		(void)chefID;
	}

	
	void addChef(chef* c)
	{
		if (c->getType() == "CS") Free_CS.enqueue(c);
		else                      Free_CN.enqueue(c);
	}

	void addScooter(scooter* s)
	{
		Free_Scooters.enqueue(s, 0);
	}

	void addTable(table* t)
	{
		
		Free_Tables.enqueue(t, -t->getFreeSeats());
	}

	void incrementTime() { currentTime++; }

	int getCurrentTime() const { return currentTime; }
	int getTotalOrders() const { return totalOrders; }

	
	void printActions()
	{
		LinkedQueue<action*> temp;
		action* a;
		int     printed = 0;

		cout << "Actions remaining: ";

		while (requestActions.dequeue(a))
		{
			if (printed < 10)
			{
				if (printed > 0) cout << ", ";
				cout << "[" << a->getTimestamp() << ", " << a->getOrderID() << "]";
				printed++;
			}
			temp.enqueue(a);
		}

		
		while (temp.dequeue(a))
			requestActions.enqueue(a);

		if (printed == 0)
			cout << "(none)";

	}

	
	LinkedQueue<order*>&   getPendODG()        { return PEND_ODG; }
	LinkedQueue<order*>&   getPendODN()        { return PEND_ODN; }
	LinkedQueue<order*>&   getPendOT()         { return PEND_OT; }
	LinkedQueue<order*>&   getPendOVN()        { return PEND_OVN; }
	Pend_OVC&              getPendOVC()        { return PEND_OVC_list; }
	priQueue<order*>&      getPendOVG()        { return PEND_OVG; }
	LinkedQueue<chef*>&    getFreeCS()         { return Free_CS; }
	LinkedQueue<chef*>&    getFreeCN()         { return Free_CN; }
	Cook_Ords&             getCooking()        { return Cooking; }
	LinkedQueue<order*>&   getRdyOT()          { return RDY_OT; }
	RDY_OV&                getRdyOV()          { return RDY_OV_list; }
	LinkedQueue<order*>&   getRdyOD()          { return RDY_OD; }
	InServ_Orders&         getInServ()         { return InServ; }
	priQueue<scooter*>&    getFreeScooters()   { return Free_Scooters; }
	priQueue<scooter*>&    getBackScooters()   { return Back_Scooters; }
	LinkedQueue<scooter*>& getMaintScooters()  { return Maint_Scooters; }
	Fit_Tables&            getFreeTables()     { return Free_Tables; }
	Fit_Tables&            getBusySharable()   { return Busy_Sharable; }
	Fit_Tables&            getBusyNoShare()    { return Busy_NoShare; }
	ArrayStack<order*>&    getFinished()       { return Finished; }
	LinkedQueue<order*>&   getCancelled()      { return Cancelled; }
};

#endif
