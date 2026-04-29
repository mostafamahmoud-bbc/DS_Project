#ifndef UI_H
#define UI_H

#include "Restaurant.h"
#include <iostream>
using namespace std;

class UI
{
public:

	void printScreen(Restaurant* R)
	{
		cout << "\nCurrent Timestep:" << R->getCurrentTime() << endl;

		
		cout << "=============== Actions List ===============" << endl;
		R->printActions();

		
		cout << "\n--------------- Pending Orders IDs ---------------" << endl;
		printOrderList("ODG", R->getPendODG());
		printOrderList("ODN", R->getPendODN());
		printOrderList("OT",  R->getPendOT());
		printOrderList("OVN", R->getPendOVN());
		printOrderList("OVC", R->getPendOVC());
		printOrderListPri("OVG", R->getPendOVG());

		
		cout << "\n--------------- Available chefs IDs ---------------" << endl;
		cout << R->getFreeCS().GetCount() << " CS : ";
		R->getFreeCS().PrintIDs();
		cout << endl;
		cout << R->getFreeCN().GetCount() << " CN : ";
		R->getFreeCN().PrintIDs();
		cout << endl;

		// cooking orders - count + [orderID, chefID]
		cout << "\n--------------- Cooking orders [Orders ID, chef ID] ---------------" << endl;
		cout << R->getCooking().GetCount() << " cooking orders: ";
		R->getCooking().PrintIDs();
		cout << endl;

		// ready orders - count + type + all IDs
		cout << "\n--------------- Ready Orders IDs ---------------" << endl;
		printOrderList("OT", R->getRdyOT());
		printOrderList("OV", R->getRdyOV());
		printOrderList("OD", R->getRdyOD());

		// available scooters - count + all IDs
		cout << "\n--------------- Available scooters IDs ---------------" << endl;
		cout << R->getFreeScooters().GetCount() << " Scooters : ";
		R->getFreeScooters().PrintIDs();
		cout << endl;

		// available tables - count + [ID, capacity, freeSeats]
		cout << "\n--------------- Available tables [ID, capacity, free seats] ---------------" << endl;
		cout << R->getFreeTables().GetCount() << " tables : ";
		R->getFreeTables().PrintIDs();
		cout << endl;

		// in-service orders - count + [orderID, S/T + resourceID]
		cout << "\n--------------- In-Service orders [order ID, scooter/Table ID] ---------------" << endl;
		cout << R->getInServ().GetCount() << " Orders: ";
		R->getInServ().PrintIDs();
		cout << endl;

		// maintenance scooters - count + IDs
		cout << "\n--------------- In-maintainance scooters IDs ---------------" << endl;
		cout << R->getMaintScooters().GetCount() << " scooters: ";
		R->getMaintScooters().PrintIDs();
		cout << endl;

		// scooters back - count + IDs
		cout << "\n--------------- Scooters Back to Restaurant IDs ---------------" << endl;
		cout << R->getBackScooters().GetCount() << " scooters: ";
		R->getBackScooters().PrintIDs();
		cout << endl;

		// cancelled orders - count + IDs
		cout << "\n--------------- Cancelled Orders IDs ---------------" << endl;
		cout << R->getCancelled().GetCount() << " cancelled: ";
		R->getCancelled().PrintIDs();
		cout << endl;

		// finished orders - count + IDs descending finish time (stack top first)
		cout << "\n--------------- Finished orders IDs ---------------" << endl;
		cout << R->getFinished().GetCount() << " Orders: ";
		R->getFinished().PrintIDs();
		cout << endl;

		cout << "\nPRESS ANY KEY TO MOVE TO NEXT STEP !" << endl;
		cin.get();
	}

private:

	void printOrderList(string type, LinkedQueue<order*>& list)
	{
		cout << list.GetCount() << " " << type << " : ";
		list.PrintIDs();
		cout << endl;
	}

	void printOrderListPri(string type, priQueue<order*>& list)
	{
		cout << list.GetCount() << " " << type << " : ";
		list.PrintIDs();
		cout << endl;
	}
};

#endif
