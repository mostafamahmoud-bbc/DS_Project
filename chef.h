#ifndef CHEF_H
#define CHEF_H

#include <iostream>
using namespace std;

class chef
{
private:
	int    ID;
	string type;   
	int    speed;  
	bool   busy;

public:

	chef(int id, string t, int spd)
	{
		ID    = id;
		type  = t;
		speed = spd;
		busy  = false;
	}

	int    getID()    const { return ID; }
	string getType()  const { return type; }
	int    getSpeed() const { return speed; }
	bool   isBusy()   const { return busy; }

	void setBusy(bool b) { busy = b; }

	

	friend ostream& operator<<(ostream& out, const chef& c)
	{
		out << "Chef [" << c.ID << "] Type: " << c.type
		    << " | Speed: " << c.speed
		    << " | Busy: "  << (c.busy ? "Yes" : "No");
		return out;
	}
};

#endif
