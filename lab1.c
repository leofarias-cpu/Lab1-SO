#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h> 
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


void findFileType(struct stat* fileInfo, char type[], int typeSize) {
    if (S_ISREG(fileInfo->st_mode)) {
        strncpy(type, "file", typeSize);

    }
    else if (S_ISDIR(fileInfo->st_mode)) {
        strncpy(type, "dir", typeSize);

    }
    else if (S_ISLNK(fileInfo->st_mode)) {
        strncpy(type, "link", typeSize);
    }
}

void list(char* path) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        fprintf(stderr, "Passed directory doesn't exist.\n");
    }

    struct dirent* dirEntry;
    while ((dirEntry = readdir(dir)) != NULL) {
        char fullName[1024];
        snprintf(fullName, sizeof(fullName), "%s/%s", path, dirEntry->d_name);
        struct stat fileInfo;

        if (lstat(fullName, &fileInfo) == 0) {
            char type[5];
            findFileType(&fileInfo, type, sizeof(type));

            printf(" - %s | %s\n", dirEntry->d_name, type);
        }
        else {

        }
    }
    closedir(dir);
}


void create(char* path) {
    FILE* file = fopen(path, "w");
    if (file == NULL) {
        perror("File was not opened succesfully");
    }
    else {
        printf("File succesfully created.\n");
    }
}


void delete(char* path) {
    if (remove(path) == 0) {
        printf("File succesfully deleted.\n");
        // Not checking if i actually can, jut trying first and seeing if it goes wrong
    }
    else {
        perror("Failed to remove file");
    }
}


void writeFile(char* path, char* text) {
    FILE* file = fopen(path, "a");
    if (file == NULL) {
        perror("File was not opened succesfully");
    }
    fputs(text, file);
    fclose(file);

}


int main(int argc, int* argv[]) {
    char command[20];
    char path[1024];

    while (1) {
        scanf("%s %s", command, path);

        if (strcmp("LIST", command) == 0) {
            list(path);
        }
        else if (strcmp("CREAT", command) == 0) {
            create(path);
        }
        else if (strcmp("READ", command) == 0) {
            printf("not implemented :(");
        }
        else if (strcmp("WRITE", command) == 0) {
            char text[1024];
            printf("What to write?\n");
            scanf("%s", text);

            writeFile(path, text);
        }
        else if (strcmp("DELETE", command) == 0) {
            delete(path);
        }
        else {
            fprintf(stderr, "Invalid command");

        }
    }
}