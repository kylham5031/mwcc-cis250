#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <semaphore.h>          // add
 
#define ORDER_QUANTITY 30
 
int main(void)
{
    // Allocate shared memory for inventory
    int *inventory = mmap(
        NULL,
        sizeof(int),
        PROT_READ | PROT_WRITE,
        MAP_SHARED | MAP_ANONYMOUS,
        -1,
        0
    );
 
    if (inventory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

  // Allocate Memory for semaphore            add
  sem_t *semaphore = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

  if (semaphore == MAP_FAILED)
    {
      perror("mmap");
      munmap (inventory, sizeof(int));
      return 1;
    }

  // Initialize semaphore               add
  sem_init(semaphore, 1, 1);
 
    *inventory = 100;
 
    printf("Starting inventory: %d\n", *inventory);
    fflush(stdout);
 
    // Create first order-processing process
    pid_t pid1 = fork();
 
    if (pid1 < 0) {
        perror("fork");
        munmap(inventory, sizeof(int));
        return 1;
    }
 
    if (pid1 == 0) {
        // Process customer order 1
        sem_wait(semaphore);          // add
        int available = *inventory;
 
        if (available >= ORDER_QUANTITY) {
            available -= ORDER_QUANTITY;
            *inventory = available;
 
            printf("Order 1 fulfilled: %d units\n",
                   ORDER_QUANTITY);
        }

        sem_post(semaphore);        // add
 
        _exit(0);
    }
 
    // Create second order-processing process
    pid_t pid2 = fork();
 
    if (pid2 < 0) {
        perror("fork");
        waitpid(pid1, NULL, 0);
        munmap(inventory, sizeof(int));
        return 1;
    }
 
    if (pid2 == 0) {
        // Process customer order 2
        sem_wait(semaphore);        // add
        int available = *inventory;
 
        if (available >= ORDER_QUANTITY) {
            available -= ORDER_QUANTITY;
            *inventory = available;
 
            printf("Order 2 fulfilled: %d units\n",
                   ORDER_QUANTITY);
        }

      sem_post(semaphore);        // add
 
        _exit(0);
    }
 
    // Wait for both order-processing processes
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
 
    printf("\nExpected inventory: 40\n");
    printf("Actual inventory:   %d\n", *inventory);
 
    // Clean up semaphore
    sem_destroy(semaphore);
    munmap(semaphore, sizeof(sem_t));
    
    // Release shared memory
    munmap(inventory, sizeof(int));
 
    return 0;
}

