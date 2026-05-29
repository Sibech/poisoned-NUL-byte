#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#define MAX_ENTRIES 20

char *chunks[MAX_ENTRIES] = {0};
int sizes[MAX_ENTRIES] = {0};

void setup() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}

void banner() {
    puts("");
    puts("______     _                          _   _   _ _   _ _       _           _       ");
    puts("| ___ \\   (_)                        | | | \\ | | | | | |     | |         | |      ");
    puts("| |_/ /__  _ ___  ___  _ __   ___  __| | |  \\| | | | | |     | |__  _   _| |_ ___ ");
    puts("|  __/ _ \\| / __|/ _ \\| '_ \\ / _ \\/ _` | | . ` | | | | |     | '_ \\| | | | __/ _ \\");
    puts("| | | (_) | \\__ \\ (_) | | | |  __/ (_| | | |\\  | |_| | |____ | |_) | |_| | ||  __/");
    puts("\\_|  \\___/|_|___/\\___/|_| |_|\\___|\\__,_| \\_| \\_/\\___/\\_____/ |_.__/ \\__, |\\__\\___|");
    puts("                                                                     __/ |        ");
    puts("                                                                    |___/         ");
    puts("");
}

void print_menu() {
    printf("\n");
    puts("1) malloc");
    puts("2) free");
    puts("3) read");
    puts("4) write");
    puts("5) exit");
}

int readint() {
    char input[16];

    printf("> ");
    fflush(stdout);

    fgets(input, sizeof(input), stdin);

    if (!input) {
        perror("fgets");
        exit(1);
    }

    return atoi(input);
}

void malloc_chunk() {
    printf("Which index (0-%d)?\n", MAX_ENTRIES - 1);
    int index = readint();

    if (index < 0 || index >= MAX_ENTRIES) {
        puts("Invalid index.");
        return;
    }

    if (chunks[index]) {
        puts("Index in use.");
        return;
    }

    printf("What size (0-4096)?\n");
    int size = readint();

    if (size < 0 || size > 4096) {
        puts("Invalid size.");
        exit(1);
    }

    chunks[index] = malloc(size);
    sizes[index] = size;
}

void free_chunk() {
    printf("Which index (0-%d)?\n", MAX_ENTRIES - 1);
    int index = readint();

    if (index < 0 || index >= MAX_ENTRIES) {
        puts("Invalid index.");
        return;
    }

    if (!chunks[index]) {
        puts("Index not in use.");
        return;
    } 
    
    free(chunks[index]);
    chunks[index] = 0;
    sizes[index] = 0;
}

void read_chunk() {
    printf("Which index (0-%d)?\n", MAX_ENTRIES - 1);
    int index = readint();

    if (index < 0 || index >= MAX_ENTRIES) {
        puts("Invalid index.");
        return;
    }

    if (!chunks[index]) {
        puts("Index not in use.");
        return;
    }
    
    printf("Data: %s\n", chunks[index]);
}

void write_chunk() {
    printf("Which index (0-%d)?\n", MAX_ENTRIES - 1);
    int index = readint();

    if (index < 0 || index >= MAX_ENTRIES) {
        puts("Invalid index.");
        return;
    }

    if (!chunks[index]) {
        puts("Index not in use.");
        return;
    }

    printf("Data?\n");
    printf("> ");
    fflush(stdout);

    int n = read(STDIN_FILENO, chunks[index], sizes[index]);
    chunks[index][n] = '\0'; // <--- OOB, if n == sizes[index] && sizes[index] % 16 == 0
}

void menu() {
    int choice;

    while (1) {
        print_menu();
    
        choice = readint();

        switch (choice)
        {
            case 1:
                malloc_chunk();
                break;
        
            case 2:
                free_chunk();
                break;

            case 3:
                read_chunk();
                break;

            case 4:
                write_chunk();
                break;

            case 5:
                puts("Exiting...");
                return;

            default:
                puts("Invalid choice.");
        }
    }
}

int main() {
    setup();
    banner();
    menu();

    return 0;
}
