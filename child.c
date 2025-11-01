#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHM_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) _exit(1);

    key_t key = ftok("shared_mem", 65);
    int shmid = shmget(key, SHM_SIZE, 0666);
    if (shmid < 0) {
        perror("shmget");
        _exit(1);
    }

    char *shm = (char*)shmat(shmid, NULL, 0);
    if (shm == (char*)-1) {
        perror("shmat");
        _exit(1);
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror("fopen");
        _exit(1);
    }

    char line[256];
    char output[SHM_SIZE] = "";
    while (fgets(line, sizeof(line), f)) {
        int sum = 0;
        int num;
        char *p = line;
        while (sscanf(p, "%d", &num) == 1) {
            sum += num;
            while (*p && *p != ' ' && *p != '\n') p++;
            while (*p == ' ') p++;
        }
        char buf[32];
        snprintf(buf, sizeof(buf), "%d\n", sum);
        strncat(output, buf, sizeof(output) - strlen(output) - 1);
    }
    fclose(f);

    strcpy(shm, output);

    shmdt(shm);
    _exit(0);
}
