1. How to Compile and Run:
All programs are complied using gcc with pthread support

    producer_consumer(question1);
        Compile:
        gcc producer_consumer.c -o producer_consumer -pthread 

        Run:
        ./producer_consumer

    sleeping_barber(question2):
        Compile:
        gcc sleeping_barber.c -o sleeping_barber -pthread

        Run:
        ./sleeping_barber

    diningPhildiningPhilosophersProblem(question3):
        Compile:
        gcc diningPhilosophersProblem.c -o philosephers -pthread

        Run:
        ./philosephers

### ******* ### ### ******* ### ### ******* ### ### ******* ### ### ******* ###

2. Program Explanation

2.1.Producer–Consumer Problem

This program implements the classic Producer–Consumer problem using a bounded buffer. 
A producer thread generates even random numbers and places them into a fixed-size buffer.
A consumer thread retrieves numbers from the buffer and prints them to the console.

The buffer size is limited, so the producer must wait when the buffer is full, and the consumer must wait when the buffer is empty.

### ******* ### ### ******* ### ### ******* ### ### ******* ### ### ******* ###
2.2 Sleeping Barber Problem

This program simulates the classic Sleeping Barber problem using threads and semaphores. The barbershop consists of one barber, one barber chair, and a limited number of waiting chairs. The barber is represented as a single thread, while each customer is represented as a separate thread. Customers arrive at random times to simulate real-world behavior.

If a customer arrives and the barber is sleeping, the customer wakes the barber and gets a haircut immediately. If the barber is busy cutting hair and there are available waiting chairs, the customer sits in the waiting room and waits for service. If all waiting chairs are occupied, the customer leaves the barbershop without receiving service. The barber serves one customer at a time and, after finishing a haircut, checks the waiting room. If there are waiting customers, the barber calls the next customer; otherwise, the barber goes back to sleep.

Synchronization between the barber and customers is achieved using semaphores and mutex locks to ensure mutual exclusion and correct signaling. This prevents race conditions on shared variables such as the number of waiting customers and guarantees that only one customer is served at a time.


### ******* ### ### ******* ### ### ******* ### ### ******* ### ### ******* ###

2.3 Dining Philosophers Problem

This program models the Dining Philosophers problem where philosophers alternate between thinking and eating.

Each philosopher is represented by a thread.
A philosopher can eat only if both neighboring philosophers are not eating.
The test() function checks whether a philosopher can start eating safely.

This solution ensures that no two neighboring philosophers eat at the same time.


### ******* ### ### ******* ### ### ******* ### ### ******* ### ### ******* ###
3. Synchronization Explanation


Producer–Consumer Synchronization

-Semaphore empty: Counts available buffer slots.
-Semaphore full: Counts filled buffer slots.
-Mutex: Protects access to the shared buffer and counter.

This prevents race conditions and ensures correct producer–consumer coordination.


Sleeping Barber Synchronization

-Semaphores are used to synchronize the barber and customers.
-Mutex protects shared variables such as the number of waiting customers.
-Customers and barber signal each other to ensure only one customer is served at a time.

This guarantees mutual exclusion and correct customer servicing.


Dining Philosophers Synchronization

-A mutex semaphore ensures mutual exclusion while accessing shared philosopher states.
-The test() function prevents deadlock by allowing a philosopher to eat only if neighbors are not eating.
-Semaphores are used in critical sections as required by the assignment.

This approach ensures deadlock-free execution and proper synchronization.


### ******* ### ### ******* ### ### ******* ### ### ******* ### ### ******* ###

4. Conclusion

These implementations demonstrate the use of semaphores and mutexes to solve classic synchronization problems in operating systems.

They prevent race conditions, ensure mutual exclusion, and maintain correct thread coordination.
