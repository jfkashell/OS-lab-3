#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define SHM_SIZE 1024

int main() {
    key_t key = ftok("shared_mem", 65);
    int shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid < 0) {
        perror("shmget");
        _exit(1);
    }

    char *shm = (char*)shmat(shmid, NULL, 0);
    if (shm == (char*)-1) {
        perror("shmat");
        _exit(1);
    }

    char filename[128];
    write(1, "Введите имя файла: ", strlen("Введите имя файла: "));
    ssize_t n = read(0, filename, sizeof(filename) - 1);
    if (n <= 0) _exit(1);
    if (filename[n - 1] == '\n') filename[n - 1] = '\0';
    else filename[n] = '\0';

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        _exit(1);
    }

    if (pid == 0) {
        execl("./child", "child", filename, NULL);
        perror("exec");
        _exit(1);
    }

    write(1, "Результаты дочернего процесса:\n", strlen("Результаты дочернего процесса:\n"));

    waitpid(pid, NULL, 0);

    write(1, shm, strlen(shm));

    shmdt(shm);
    shmctl(shmid, IPC_RMID, NULL);
    _exit(0);
}
