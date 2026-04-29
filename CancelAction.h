#ifndef CANCEL_ACTION_H
#define CANCEL_ACTION_H

#include "action.h"
#include "Restaurant.h"

class CancelAction : public action
{
public:

	CancelAction(int time, int id) : action(time, id)
	{
	}

	void Act(Restaurant* R)
	{
		R->cancelOrder(orderID);
	}
};

#endif
