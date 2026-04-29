#ifndef TABLE_H
#define TABLE_H

#include <iostream>
using namespace std;

class table
{
private:
	int ID;
	int capacity;
	int freeSeats;

public:

	table(int id, int cap)
	{
		ID        = id;
		capacity  = cap;
		freeSeats = cap;
	}

	int getID()        const { return ID; }
	int getCapacity()  const { return capacity; }
	int getFreeSeats() const { return freeSeats; }

	void reserveSeats(int n) { freeSeats -= n; }
	void releaseSeats(int n) { freeSeats += n; }

	

	friend ostream& operator<<(ostream& out, const table& t)
	{
		out << "Table [" << t.ID << "]"
		    << " | Capacity: "  << t.capacity
		    << " | FreeSeats: " << t.freeSeats;
		return out;
	}
};

#endif
