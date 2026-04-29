#include <iostream>
#include "Restaurant.h"
#include "UI.h"

using namespace std;


static unsigned int seed = 12345;

int myRand()
{
	seed = seed * 1664525 + 1013904223;
	return (int)((seed >> 1) & 0x7fffffff);
}

void setSeed(unsigned int s)
{
	seed = s;
}

int randBetween(int min, int max)
{
	return min + myRand() % (max - min + 1);
}

bool chance(int percent)
{
	return (myRand() % 100) < percent;
}
chef* pickRandomChef(Restaurant* R)
{
	int available[2];
	int count = 0;

	if (!R->getFreeCS().isEmpty()) available[count++] = 0;
	if (!R->getFreeCN().isEmpty()) available[count++] = 1;

	if (count == 0) return nullptr;

	int   choice = available[myRand() % count];
	chef* c = nullptr;

	if (choice == 0) R->getFreeCS().dequeue(c);
	else             R->getFreeCN().dequeue(c);

	return c;
}
order* pickTopPending(Restaurant* R)
{
	int available[6];
	int count = 0;

	if (!R->getPendODG().isEmpty()) available[count++] = 0;
	if (!R->getPendODN().isEmpty()) available[count++] = 1;
	if (!R->getPendOT().isEmpty())  available[count++] = 2;
	if (!R->getPendOVN().isEmpty()) available[count++] = 3;
	if (!R->getPendOVC().isEmpty()) available[count++] = 4;
	if (!R->getPendOVG().isEmpty()) available[count++] = 5;

	if (count == 0) return nullptr;

	int    choice = available[myRand() % count];
	order* o      = nullptr;

	if      (choice == 0) R->getPendODG().dequeue(o);
	else if (choice == 1) R->getPendODN().dequeue(o);
	else if (choice == 2) R->getPendOT().dequeue(o);
	else if (choice == 3) R->getPendOVN().dequeue(o);
	else if (choice == 4) R->getPendOVC().dequeue(o);
	else
	{
		int pri;
		R->getPendOVG().dequeue(o, pri);
	}
	return o;
}





void moveToReady(Restaurant* R, order* o)
{
	string type = o->getType();

	if      (type == "OT")                                     R->getRdyOT().enqueue(o);
	else if (type == "OVC" || type == "OVG" || type == "OVN") R->getRdyOV().enqueue(o);
	else                                                       R->getRdyOD().enqueue(o);
}


order* pickRandomCooking(Restaurant* R)
{
	if (R->getCooking().isEmpty()) return nullptr;

	priQueue<order*> temp;
	order* current;
	int    pri;
	int    total = R->getCooking().GetCount();

	if (total == 0) return nullptr;

	int target = myRand() % total;
	int index  = 0;
	order* picked = nullptr;

	while (R->getCooking().dequeue(current, pri))
	{
		if (index == target && picked == nullptr)
			picked = current;
		else
			temp.enqueue(current, pri);
		index++;
	}

	order* o;
	int    p;
	while (temp.dequeue(o, p))
		R->getCooking().enqueue(o, p);
	if (picked != nullptr)
	{
		int chefid = picked->getAssignedChefID();
		
	}

	return picked;
}

order* pickTopReady(Restaurant* R)
{
	int available[3];
	int count = 0;

	if (!R->getRdyOT().isEmpty()) available[count++] = 0;
	if (!R->getRdyOV().isEmpty()) available[count++] = 1;
	if (!R->getRdyOD().isEmpty()) available[count++] = 2;

	if (count == 0) return nullptr;

	int    choice = available[myRand() % count];
	order* o      = nullptr;

	if      (choice == 0) R->getRdyOT().dequeue(o);
	else if (choice == 1) R->getRdyOV().dequeue(o);
	else                  R->getRdyOD().dequeue(o);

	return o;
}


void generateOrders(Restaurant* R)
{
	string types[6] = { "ODG", "ODN", "OT", "OVC", "OVG", "OVN" };

	for (int i = 1; i <= 500; i++)
	{
		string t       = types[myRand() % 6];
		int    reqTime = randBetween(1, 100);
		int    sz      = randBetween(1, 10);
		double pr      = (double)randBetween(50, 500);

		order* o = nullptr;

		if (t == "ODG" || t == "ODN")
		{
			int  numSeats = randBetween(1, 8);
			int  dur      = randBetween(2, 10);
			bool share    = chance(50);
			o = new order(i, t, reqTime, sz, pr, numSeats, dur, share);
		}
		else if (t == "OVC" || t == "OVG" || t == "OVN")
		{
			double dist = (double)randBetween(100, 5000);
			o = new order(i, t, reqTime, sz, pr, dist);
		}
		else
		{
			o = new order(i, t, reqTime, sz, pr);
		}

		R->addOrder(o);
	}
}


void simulate(Restaurant* R, UI* ui)
{
	int finishedCount  = 0;
	int cancelledCount = 0;
	int totalOrders    = R->getTotalOrders();

	
	while (finishedCount + cancelledCount < totalOrders)
	{
		R->incrementTime();

		
		for (int i = 0; i < 30; i++)
		{
			
			order* o = pickTopPending(R);
			if (o == nullptr) break;

			
			chef* c = pickRandomChef(R);
			if (c == nullptr)
			{
				R->addOrder(o);
				break;
			}

			o->setOrderChef(c);
			o->setAssignedChefID(c->getID());
			c->setBusy(true);

			
			R->getCooking().enqueue(o, o->getSize());
		}

		
		for (int i = 0; i < 15; i++)
		{
			if (!chance(75)) continue;

			
			order* o = pickRandomCooking(R);
			if (o == nullptr) break;
			chef* c = o->getAssignedChef();
			R->addChef(c);
			moveToReady(R, o);
		}

		
		for (int i = 0; i < 10; i++)
		{
			
			order* o = pickTopReady(R);
			if (o == nullptr) break;

			string type = o->getType();

			if (type == "OT")
			{
				
				R->getFinished().push(o);
				finishedCount++;
			}
			else if (type == "OVC" || type == "OVG" || type == "OVN")
			{
				
				scooter* s  = nullptr;
				int      pri = 0;

				if (!R->getFreeScooters().isEmpty())
				{
					R->getFreeScooters().dequeue(s, pri);
					o->setAssignedResourceID(s->getID());
					R->getInServ().enqueue(o, (int)o->getDistance());
				}
				else
				{
					
					R->getRdyOV().enqueue(o);
				}
			}
			else
			{
				
				table* t = nullptr;

				if (R->getFreeTables().getBest(o->getSeats(), t))
				{
					t->reserveSeats(o->getSeats());
					o->setAssignedResourceID(t->getID());
					R->getInServ().enqueue(o, o->getDuration());
				}
				else
				{
					
					R->getRdyOD().enqueue(o);
				}
			}
		}

		
		{
			int    randomID  = randBetween(1, R->getTotalOrders());
			order* cancelled = nullptr;

			if (R->getPendOVC().CancelOrder(randomID, cancelled))
			{
				R->getCancelled().enqueue(cancelled);
				cancelledCount++;
			}
		}

		
		{
			int    randomID  = randBetween(1, R->getTotalOrders());
			order* cancelled = nullptr;

			if (R->getRdyOV().CancelOrder(randomID, cancelled))
			{
				R->getCancelled().enqueue(cancelled);
				cancelledCount++;
			}
		}

		
		{
			int    randomID  = randBetween(1, R->getTotalOrders());
			order* cancelled = nullptr;

			if (R->getCooking().CancelOrder(randomID, cancelled))
			{
				R->getCancelled().enqueue(cancelled);
				cancelledCount++;
				cancelled->setAssignedChefID(0);
			}
		}

		
		if (chance(25))
		{
			order* o  = nullptr;
			int    pri = 0;

			if (R->getInServ().dequeue(o, pri))
			{
				R->getFinished().push(o);
				finishedCount++;

				string type = o->getType();

				if (type == "OVC" || type == "OVG" || type == "OVN")
				{
					
					scooter* s = new scooter(o->getAssignedResourceID(), 150, 5);
					R->getBackScooters().enqueue(s, -(int)o->getDistance());
				}
				else if (type == "ODG" || type == "ODN")
				{
					
					table* t = nullptr;
					if (R->getFreeTables().getBest(1, t))
					{
						t->releaseSeats(o->getSeats());
						R->getFreeTables().enqueue(t, -t->getFreeSeats());
					}
					else
					{
						
						table* newT = new table(o->getAssignedResourceID(), o->getSeats());
						R->getFreeTables().enqueue(newT, -newT->getFreeSeats());
					}
				}
			}
		}

		if (chance(50))
		{
			scooter* s  = nullptr;
			int      pri = 0;

			if (R->getBackScooters().dequeue(s, pri))
			{
				if (chance(50))
					R->getFreeScooters().enqueue(s, 0);
				else
					R->getMaintScooters().enqueue(s);
			}
		}

		
		if (chance(50))
		{
			scooter* s = nullptr;
			if (R->getMaintScooters().dequeue(s))
				R->getFreeScooters().enqueue(s, 0);
		}

		
		ui->printScreen(R);

		
		if (R->getCurrentTime() > 5000) break;
	}

	cout << "\n========== Simulation Done ==========" << endl;
	cout << "Total timesteps : " << R->getCurrentTime() << endl;
	cout << "Finished orders : " << finishedCount       << endl;
	cout << "Cancelled orders: " << cancelledCount      << endl;
}

int main()
{
	unsigned int userSeed;
	cout << "Enter a seed number for random simulation: ";
	cin  >> userSeed;
	cin.ignore();
	setSeed(userSeed);

	Restaurant* R  = new Restaurant();
	UI*         ui = new UI();

	// add chefs
	for (int i = 1; i <= 5; i++)
		R->addChef(new chef(i, "CS", 3));
	for (int i = 6; i <= 15; i++)
		R->addChef(new chef(i, "CN", 2));

	// add scooters
	for (int i = 1; i <= 10; i++)
		R->addScooter(new scooter(i, 150, 5));

	// add tables
	for (int i = 1; i <= 5; i++)
		R->addTable(new table(i, 4));
	for (int i = 6; i <= 10; i++)
		R->addTable(new table(i, 6));
	for (int i = 11; i <= 15; i++)
		R->addTable(new table(i, 8));

	// generate 500 random orders across all pending lists
	generateOrders(R);

	// run simulation
	simulate(R, ui);

	delete R;
	delete ui;

	return 0;
}
