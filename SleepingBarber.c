/*
* Sleeping Barber Problem in C
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdbool.h>

//Initialize functions for the barber and customer
void *funBarber(void *arg);
void *funCustomer(void *arg);

sem_t customerNum; // Semaphore to count waiting customers
sem_t barberNum;   // Semaphore to count available barbers
sem_t waitingRoom; // Semaphore to control access to the waiting room

int available_chairs = 5; // Number of available chairs in the waiting room
int waiting_customers = 0; // Number of customers currently waiting
bool isBarberOpen = true; // Flag to indicate if the barber shop is open

void *funBarber(void *arg) {
    while(isBarberOpen) {
        sem_wait(&customerNum); // Wait for a customer to arrive

        if(!isBarberOpen) {
            printf("No customers. Barber is sleeping.\n");
            break; // Exit the loop if the barber shop is closed
        }

        sem_wait(&waitingRoom); // Wait for access to the waiting room

        waiting_customers--; // Decrease the count of waiting customers
        printf("Number of waiting customers: %i\n", waiting_customers);

        sem_post(&barberNum); // Signal that the barber is ready to cut hair
        sem_post(&waitingRoom); // Release access to the waiting room

        printf("Barber is cutting hair.\n");
        sleep(rand() % 5 + 1); // Simulate time taken to cut hair (1 to 5 seconds)
    }

    return NULL;
}

void *funCustomer(void *arg) {
    sleep(rand() % 5 + 1); // Simulate time for customer to arrive (1 to 5 seconds)
    sem_wait(&waitingRoom); // Wait for access to the waiting room

    if(waiting_customers < available_chairs) {
        waiting_customers++; // Increase the count of waiting customers
        printf("Number of waiting customers: %i\n", waiting_customers);

        sem_post(&customerNum); // Signal that a customer has arrived
        sem_post(&waitingRoom); // Release access to the waiting room

        sem_wait(&barberNum); // Wait for the barber to be ready
        printf("Customer is getting a haircut.\n");
    } else {
        printf("No available chairs. Customer is leaving.\n");
        sem_post(&waitingRoom); // Release access to the waiting room
    }

    return NULL;
}


int main() {
    pthread_t barber_thread, customer_thread[10];

    // Initialize semaphores
    sem_init(&customerNum, 0, 0); // No customers initially available
    sem_init(&barberNum, 0, 0);   // No barbers initially available
    sem_init(&waitingRoom, 0, 1); // Only one thread can access the waiting room at a time

    // Create barber thread
    pthread_create(&barber_thread, NULL, funBarber, NULL);

    // Create multiple customer threads
    for(int i = 0; i < 10; i++) {
        int *customer_id = malloc(sizeof(int));
        *customer_id = i; // Assign a unique ID to each customer
        pthread_create(&customer_thread[i], NULL, funCustomer, customer_id);
    }

    // Join customer threads
    for(int i = 0; i < 10; i++) {
        pthread_join(customer_thread[i], NULL);
    }

    isBarberOpen = false; // Close the barber shop after all customers have been served
    printf("All customers served.\n");

    sem_post(&customerNum); // Wake up the barber to exit
    pthread_join(barber_thread, NULL); // Join barber thread

    return 0;
}