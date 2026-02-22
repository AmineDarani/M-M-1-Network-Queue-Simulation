#ifndef EVENT_H
#define EVENT_H

enum Type{
	observer,
	arrival,
	departure
};

class Event{
	Type type;
	double time;
public:
	Event(Type, double);
	double getTime() const;
	Type getType() const;
};

#endif
