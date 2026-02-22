
# M/M/1 and M/M/1/K Network Queue Simulation

## Overview

A discrete-event network queue simulation that models packet transmission using M/M/1 and M/M/1/K queueing systems.
The project analyzes congestion, buffer behavior, packet loss, 
and server utilization under varying traffic loads using Poisson arrivals and exponential service times.

---

## Queue Simulation Design

### Queue Types

* **M/M/1**: Single server with infinite buffer
* **M/M/1/K**: Single server with finite buffer of size ( K )

### Event Types

The simulation uses three event queues:

* **Arrival events**
* **Departure events**
* **Observation events**

Each event contains:

* Event type (arrival, departure, observation)
* Event time

Events are processed in chronological order.

---

## Simulation Logic

### Arrival Events

* Generated using exponential inter-arrival times.
* If the buffer is full (M/M/1/K), packets are dropped.
* Departure events are scheduled based on service times and queue state.

### Departure Events

* Remove packets from the queue.
* Increment successful departure counter.

### Observation Events

* Observe queue state without altering it.
* Track:

  * Idle time
  * Number of packets in the queue

Observation events occur at a rate **three times higher** than arrival events.

---

## Performance Metrics

After simulation completion, the following metrics are computed:

* **Simulation time**
* **Number of arrival packets**
* **Number of departed packets**
* **Number of observations**
* **Packet loss probability**
$P_{\text{loss}} = \frac{\text{arrivals} - \text{departures}}{\text{arrivals}}$

* **Average number of packets in queue**
$E[N] = \frac{\sum \text{queue size at observation}}{\text{number of observations}}$
* **Average idle time**
$\text{Idle Time} = \frac{\text{idle observations}}{\text{number of observations}}$

---

## Stability Testing (M/M/1)

The simulation was tested for stability using two different run times:

| Simulation Time | Avg. Packets in Queue | Idle Time |
| --------------- | --------------------- | --------- |
| 10,000          | 8.85905               | 0.102238  |
| 20,000          | 8.84222               | 0.101225  |

The results differ by less than **5%**, indicating the simulation is stable.

---

## Traffic Analysis (M/M/1/K)

For the finite-buffer case:

* Buffer size: **K = 10**
* Traffic intensity (ρ) varied from **0.25 to 0.95** (step size 0.1)


| Traffic Intensity (ρ) | Arrival Packets | Departed Packets | Packet Loss Avg | Avg. Packets in Queue | Idle Time |
|----------------------|-----------------|------------------|-----------------|----------------------|-----------|
| 0.35 | 291,505 | 291,500 | 1.71524e-05 | 0.537307 | 0.649592 |
| 0.45 | 375,850 | 375,776 | 1.96839e-04 | 0.813844 | 0.549980 |
| 0.55 | 457,899 | 457,416 | 0.00105482 | 1.20938  | 0.450799 |
| 0.65 | 541,998 | 539,352 | 0.00484889 | 1.76422  | 0.352712 |
| 0.75 | 625,800 | 615,884 | 0.0147316 | 2.50873  | 0.261083 |
| 0.85 | 707,800 | 682,691 | 0.0343833 | 3.41224  | 0.183009 |
| 0.95 | 791,220 | 737,019 | 0.0685831 | 4.46016  | 0.117522 |


### Observations

* Higher traffic → more packets in the queue
* Higher traffic → lower idle time
* Packet loss increases with traffic intensity

### Theoretical Consistency

Simulation results align with queueing theory expectations:

* Increased traffic reduces idle time
* Average queue size increases
* Packet loss probability rises as buffer saturation occurs

---

## Key Features

* Discrete-event simulation engine
* Exponential random variable generation
* Supports infinite and finite buffers
* Stability verification
* Traffic sensitivity analysis
* Theoretical validation against queueing models

---

