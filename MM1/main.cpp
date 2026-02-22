#include <iostream>
#include <malloc.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include <Event.h>
#include <queue>
#include <cmath>

using namespace std;
queue<Event*> observerQueue;
queue<Event*> arrivalQueue;
queue<Event*> departureQueue;
double L = 12000;
double C = 1000000;
double util = 0.25;
double lambda = 75;
double alpha = 3*lambda;
double simulationTime = 10000;
int numberofDepartures=0;
int numberofArrival=0;
int numberofObservation=0;
int numberofDroppedpackets=0;
int numberOfPacketsInQueue=0;
int idletime=0;
//change the queue size here
int queuesize = 10;

double getexpoRandVariable(double functionlambda) {

	double uRanValue = (rand())/((double)(RAND_MAX));
    double value = (double)(-(log(1-uRanValue))/functionlambda);


    //due to a undefiable bug in my system I decided to add this line
    //where if the value outputs infinite instead of actual value
    // then a new random variable is generated instead of the inf one
    if(isinf(value)){
            (value= getexpoRandVariable(functionlambda));
    }
	return value;
}

//generates packet arrivals for the entire simulation time
void packetarrivaleventgenerator(){
    double packetarrivaltimetotal = 0;
    double packetarivaltime = 0;
    while(packetarrivaltimetotal < simulationTime){
        packetarivaltime = getexpoRandVariable(lambda);
        packetarrivaltimetotal +=  packetarivaltime;
        arrivalQueue.push(new Event(arrival, packetarrivaltimetotal));
    }
}
//generates obesrver events for the entire simulation time
void observereventgenerator(){
    double observereventtimetotal = 0;
    double observereventtime = 0;
    while(observereventtimetotal < simulationTime){
        observereventtime = getexpoRandVariable(alpha);
        observereventtimetotal +=  observereventtime;
        observerQueue.push(new Event(observer, observereventtimetotal));
    }
}


Event * getNextEvent() {
	if (observerQueue.size()>0 && arrivalQueue.size()>0 && departureQueue.size()>0) {
		Event *observerEvent = observerQueue.front();
		Event *arrivalEvent = arrivalQueue.front();
		Event *departureEvent = departureQueue.front();
		Event *nextEvent = arrivalEvent;
		if (observerEvent->getTime() < arrivalEvent->getTime()) {
			nextEvent = observerEvent;
		}
		return nextEvent->getTime() < departureEvent->getTime() ? nextEvent : departureEvent;
	}
	else if (observerQueue.size()>0 && arrivalQueue.size()>0) {
		Event* observerEvent = observerQueue.front();
		Event* arrivalEvent = arrivalQueue.front();
		return observerEvent->getTime() < arrivalEvent->getTime() ? observerEvent : arrivalEvent;
	}
	else if (observerQueue.size()>0 && departureQueue.size()>0) {
		Event* observerEvent = observerQueue.front();
		Event* departureEvent = departureQueue.front();
		return observerEvent->getTime() < departureEvent->getTime() ? observerEvent : departureEvent;
	}
	else if (arrivalQueue.size()>0 && departureQueue.size()>0) {
		Event* arrivalEvent = arrivalQueue.front();
		Event* departureEvent = departureQueue.front();
		return arrivalEvent->getTime() < departureEvent->getTime() ? arrivalEvent : departureEvent;
	} else if (observerQueue.size()>0) {
		return observerQueue.front();
	} else if (arrivalQueue.size()>0) {
		return arrivalQueue.front();
	} else if (departureQueue.size()>0) {
		return departureQueue.front();
	}
	return departureQueue.front();
}

void handleArrivalEvent(Event *event) {
	numberofArrival++;
	arrivalQueue.pop();

	if (departureQueue.size() < queuesize) {
		double transmisiontime = getexpoRandVariable(1/L)/C;
        if (departureQueue.size() == 0) {
			transmisiontime += event->getTime();
		} else {
			transmisiontime += departureQueue.back()->getTime();
		}
		departureQueue.push(new Event(departure, transmisiontime));
	} else {
		numberofDroppedpackets++;
	}
}
void handleDepartureEvent() {
	numberofDepartures++;
	departureQueue.pop();
}

void handleObserverEvent() {

	numberofObservation++;
	observerQueue.pop();
	if (departureQueue.size() == 0){
		idletime++;
	} else {
		numberOfPacketsInQueue += departureQueue.size();
	}
}

int main()
{
    srand((unsigned)time(0));
    // Question 1 : code to show that after a 1000 attempts the
    // average exponential random variable will be very close to 1/lambda
    double Grandom= 0.0;
    int i =0;
    double total = 0;

    while(i<=1000){
        Grandom = getexpoRandVariable(lambda);
        total = total + Grandom;
        i++;
    }
    cout<< "The Theoritical avrage with " << lambda <<"(for "<< util<<") : " << ((double)1/lambda)<<'\n';
    cout<< "Generated random with Lambda after 1000 attempts : "<< total/1000<<'\n';
    // Question 2:
    //remove the for loop and the new lambda values to do 1 simulation
	for (util = 0.25; util <= 0.95; util += 0.1) {
		lambda = (util * C)/L;
		alpha = 3 * lambda;
		numberofDepartures=0;
        numberofArrival=0;
        numberofObservation=0;
        numberofDroppedpackets=0;
        numberOfPacketsInQueue=0;
        idletime=0;
        //generating packet arrivals events for the whole simulation
        packetarrivaleventgenerator();
        observereventgenerator();

        while (observerQueue.size() > 0 || arrivalQueue.size() > 0 || departureQueue.size() > 0) {
            Event *event = getNextEvent();
            if (event->getType() == observer) {
                handleObserverEvent();
            } else if (event->getType() == arrival) {
                handleArrivalEvent(event);
            } else {
                handleDepartureEvent();
            }
        }
        cout<< "Simulation time:" << simulationTime<<'\n';
        cout<< "Utilization : " << util <<'\n';
        cout<< "queue size : "<< queuesize<<'\n';
        cout << "Number of arrival packets : " << numberofArrival<<'\n';
        cout << "Number of departed packets : " << numberofDepartures<<'\n';
        cout << "Number of observations : " << numberofObservation<<'\n';
        cout << "Packet loss average : " << (double)(numberofArrival-numberofDepartures)/numberofArrival << '\n';
 		cout << "Average number of packets in the queue: " <<  (double) numberOfPacketsInQueue/numberofObservation << '\n';
		cout << "idle time : " << (double) idletime/numberofObservation<<"\n\n";
	}


    return 0;
}
