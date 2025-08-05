#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pthread.h>
#include <fcntl.h>



int square_result;
int final_result;

// Thread 1: Calculates square of the number
void* thread1_func(void* arg) {
    int* num_ptr = (int*)arg;
    int num = *num_ptr;

    square_result = num * num;
    printf("Thread 1: Square of %d is %d\n", num, square_result);

    pthread_exit(NULL);
}

// Thread 2: Adds original number + square, returns result
void* thread2_func(void* arg) {
    int* num_ptr = (int*)arg;
    int num = *num_ptr;

    final_result = num + square_result;
    printf("Thread 2: Sum of %d and %d is %d\n", num, square_result, final_result);

    pthread_exit((void*)&final_result);
}


int main() {
    pid_t pid = fork();
    int fd,number;
    if (pid < 0) {
        perror("fork failed");
        return 1;
    } else if (pid == 0) {
        // This is the child process
        printf("Child: Calling program2...\n");

        // Call program2 using execl (assumes program2 is in the same directory)
        execl("./program2", "program2", (char *)NULL);

        // If execl fails
        perror("execl failed");
        exit(1);
    } else {
        // This is the parent process
//        printf("Parent: Waiting for child to finish...\n");
  //      wait(NULL);  // Wait for the child to finish
    //    printf("Parent: Child has finished execution.\n");

//        printf("Parent: Child terminated. Now reading from FIFO...\n");

        fd = open("FIFO", O_RDONLY);
        if (fd == -1) {
            perror("open failed");
            return 1;
        }

        wait(NULL);

        if (read(fd, &number, sizeof(int)) == -1) {
            perror("read failed");
            close(fd);
            return 1;
        }
       close(fd);
        printf("Parent: received number from FIFO : %d\n",number);
    }

     // Create and run threads

      pthread_t tid1, tid2;

        pthread_create(&tid1, NULL, thread1_func, &number);
        pthread_join(tid1, NULL);  // ensure square_result is ready

        void* ret_val;
        pthread_create(&tid2, NULL, thread2_func, &number);
        pthread_join(tid2, &ret_val);

        int result = *(int*)ret_val;
        printf("Main thread: Final result (number + square) = %d\n", result);
    
    return 0;
}
