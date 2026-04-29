#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include "chef.h"
using namespace std;

class order
{
private:
	int    ID;
	string type;       
	int    requestTime;
	int    size;
	double price;

	
	int    seats;
	int    duration;
	bool   canShare;

	
	double distance;

	
	int    assignTime;
	int    readyTime;
	int    serviceTime;
	int    finishTime;

	
	int    assignedChefID;     
	int    assignedResourceID;

	chef* OrderChef;

public:

	
	order(int id, string t, int reqTime, int sz, double pr, int numSeats, int dur, bool share,chef* Chef=nullptr)
	{
		ID                 = id;
		type               = t;
		requestTime        = reqTime;
		size               = sz;
		price              = pr;
		seats              = numSeats;
		duration           = dur;
		canShare           = share;
		distance           = 0;
		assignTime         = 0;
		readyTime          = 0;
		serviceTime        = 0;
		finishTime         = 0;
		assignedChefID     = 0;
		assignedResourceID = 0;
		OrderChef = Chef;
	}

	
	order(int id, string t, int reqTime, int sz, double pr, double dist, chef*Chef = nullptr)
	{
		ID                 = id;
		type               = t;
		requestTime        = reqTime;
		size               = sz;
		price              = pr;
		distance           = dist;
		seats              = 0;
		duration           = 0;
		canShare           = false;
		assignTime         = 0;
		readyTime          = 0;
		serviceTime        = 0;
		finishTime         = 0;
		assignedChefID     = 0;
		assignedResourceID = 0;
		OrderChef = Chef;
	}

	
	order(int id, string t, int reqTime, int sz, double pr, chef* Chef = nullptr)
	{
		ID                 = id;
		type               = t;
		requestTime        = reqTime;
		size               = sz;
		price              = pr;
		seats              = 0;
		duration           = 0;
		canShare           = false;
		distance           = 0;
		assignTime         = 0;
		readyTime          = 0;
		serviceTime        = 0;
		finishTime         = 0;
		assignedChefID     = 0;
		assignedResourceID = 0;
		OrderChef = Chef;
	}

	
	int    getID()                 const { return ID; }
	string getType()               const { return type; }
	int    getRequestTime()        const { return requestTime; }
	int    getSize()               const { return size; }
	double getPrice()              const { return price; }
	int    getSeats()              const { return seats; }
	int    getDuration()           const { return duration; }
	bool   getCanShare()           const { return canShare; }
	double getDistance()           const { return distance; }
	int    getAssignTime()         const { return assignTime; }
	int    getReadyTime()          const { return readyTime; }
	int    getServiceTime()        const { return serviceTime; }
	int    getFinishTime()         const { return finishTime; }
	int    getAssignedChefID()     const { return assignedChefID; }
	int    getAssignedResourceID() const { return assignedResourceID; }
	chef* getAssignedChef() const { return OrderChef; }


	void setAssignTime        (int t) { assignTime         = t; }
	void setReadyTime         (int t) { readyTime          = t; }
	void setServiceTime       (int t) { serviceTime        = t; }
	void setFinishTime        (int t) { finishTime         = t; }
	void setAssignedChefID    (int i) { assignedChefID     = i; }
	void setAssignedResourceID(int i) { assignedResourceID = i; }
	void setOrderChef(chef* Chef) { OrderChef = Chef; }

	

	friend ostream& operator<<(ostream& out, const order& o)
	{
		out << "Order [" << o.ID << "] Type: " << o.type
		    << " | ReqTime: " << o.requestTime
		    << " | Size: "    << o.size
		    << " | Price: "   << o.price;

		if (o.type == "ODG" || o.type == "ODN")
			out << " | Seats: "    << o.seats
			    << " | Duration: " << o.duration
			    << " | CanShare: " << (o.canShare ? "Yes" : "No");

		if (o.type == "OVC" || o.type == "OVG" || o.type == "OVN")
			out << " | Distance: " << o.distance;

		return out;
	}
};

#endif
