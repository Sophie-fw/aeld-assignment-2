#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

char* writefile;
char* writestr;

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Incorrect number of arguments provided! Expected usage:\n");
        printf("writer writefile writestr\n");
        return 1;
    }

    writefile = argv[1];
    writestr = argv[2];

    int fd = open(writefile,O_WRONLY|O_CREAT|O_TRUNC,0644);
    if (fd==-1) {
        switch (errno) {
            case 2:
                printf("%s: %s \n",strerror(errno),writefile);
                break;
            default:
                printf("Error! Code: %d - %s \n",errno, strerror(errno));
                break;
        }
        return 1;
    }

    int err = write(fd, writestr,strlen(writestr));
    if (err==-1) {
        printf("Error! Code: %d - %s \n",errno, strerror(errno));
        err = close(fd);
        if (err==-1) {
            printf("Error! Code: %d - %s \n",errno, strerror(errno));
        }
        return -1;
    }



    err = close(fd);
    if (err==-1) {
        printf("Error! Code: %d - %s \n",errno, strerror(errno));
    }
}