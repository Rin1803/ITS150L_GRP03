// 1 - Required libraries
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    // 2 - Declaration of file descriptors
    int fd[2];                 
    pid_t jpt;
    
    // Message that will be send 
    char message[] = "MAPUA";  
    char buffer[50];

    // 3 - Creating the pipe
    if(pipe(fd) == -1) {
        perror("Pipe failed");
        exit(1);
    }

    // 4 - Forking Process 
    jpt = fork();
    if(jpt < 0) {
        perror("Fork failed");
        exit(1);
    }

    // Child and Parent Process lolz
    if(jpt == 0) {
        // 5 - Child code when sending the message
        close(fd[0]);
        write(fd[1], message, strlen(message)+1);
        close(fd[1]);   
        exit(0);
    }
    
    else{
        // 6 - Parent code when reading the message
        close(fd[1]);   
        read(fd[0], buffer, sizeof(buffer));
        close(fd[0]); 

        //Printing Outputs lolz
        printf("Parent PID: %d\n", getpid());
        printf("Child PID: %d\n", jpt);
        printf("Received message: %s\n", buffer);

        wait(NULL);
    }
    return 0;
}
