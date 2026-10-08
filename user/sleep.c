#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    if (argc <= 1) {
        fprintf(2, "Usage: sleep number[uint] [...]\n");
        exit(1);
    }

    for (int i = 0; i < argc; i++) {
        int sleep_count = atoi(argv[1]);
        pause(sleep_count);
    }

    exit(0);
}
