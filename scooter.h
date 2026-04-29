#ifndef SCOOTER_H
#define SCOOTER_H

#include <iostream>
using namespace std;

class scooter
{
private:
	int    ID;
	double speed;
	int    mainDuration;
	int    ordersDelivered;
	double distanceCut;

public:

	scooter(int id, double spd, int mainDur)
	{
		ID               = id;
		speed            = spd;
		mainDuration     = mainDur;
		ordersDelivered  = 0;
		distanceCut      = 0;
	}

	int    getID()              const { return ID; }
	double getSpeed()           const { return speed; }
	int    getMainDuration()    const { return mainDuration; }
	int    getOrdersDelivered() const { return ordersDelivered; }
	double getDistanceCut()     const { return distanceCut; }

	void setDistanceCut(double d) { distanceCut = d; }
	void incrementOrders()        { ordersDelivered++; }

	

	friend ostream& operator<<(ostream& out, const scooter& s)
	{
		out << "Scooter [" << s.ID << "]"
		    << " | Speed: "   << s.speed
		    << " | MainDur: " << s.mainDuration
		    << " | Orders: "  << s.ordersDelivered;
		return out;
	}
};

#endif
