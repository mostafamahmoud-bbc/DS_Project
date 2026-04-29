#ifndef REQUEST_ACTION_H
#define REQUEST_ACTION_H

#include "action.h"
#include "order.h"
#include "Restaurant.h"

class RequestAction : public action
{
private:
	order* newOrder;

public:

	RequestAction(int time, int id, order* o) : action(time, id)
	{
		newOrder = o;
	}

	void Act(Restaurant* R)
	{
		R->addOrder(newOrder);
	}

	~RequestAction()
	{
		
	}
};

#endif
