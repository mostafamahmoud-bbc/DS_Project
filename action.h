#ifndef ACTION_H
#define ACTION_H

class Restaurant;

class action
{
protected:
	int timestamp;
	int orderID;

public:

	action(int time, int id)
	{
		timestamp = time;
		orderID   = id;
	}

	int getTimestamp() const { return timestamp; }
	int getOrderID()   const { return orderID; }

	virtual void Act(Restaurant* R) = 0;

	virtual ~action() {}
};

#endif
