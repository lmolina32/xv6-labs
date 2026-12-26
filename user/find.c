#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

#define BUFSIZ 1<<9

void find(char *dir_path, char *pattern);

int main(int argc, char *argv[]){
    if (argc != 3){
        printf("find: expects two arguments <directory> <expression>\n");
        exit(1);
    }
    find(argv[1], argv[2]); 
    exit(0);
}

void find(char *dir_path, char *pattern){
    char          buffer[BUFSIZ], *p, *o; 
    int           fd;
    struct dirent de;
    struct stat   st;
    if ((fd = open(dir_path, O_RDONLY))  < 0){
        fprintf(2, "find: cannot open %s\n", dir_path);
        exit(0);
    }

    if (fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", dir_path);
        close(fd);
        exit(0);
    }

    switch(st.type){
        case T_DIR:
            if (strlen(dir_path) + 1 + DIRSIZ + 1 > sizeof buffer){
                fprintf(2, "find: path too long\n");
                break;
            }
            strcpy(buffer, dir_path);
            p = buffer + strlen(buffer);
            *p++ = '/';
            o = p;
            while (read(fd, &de, sizeof(de))  == sizeof(de)){
                if (de.inum == 0) continue;
                memmove(p, de.name, DIRSIZ);
                p += strlen(de.name);
                *p++ = 0; 
                if (stat(buffer, &st) < 0){
                    fprintf(2, "find: cannot stat %s\n", buffer);
                    continue;
                }

                switch(st.type){ 
                    case T_DIR:
                        if (strcmp(".", de.name) == 0 || strcmp("..", de.name) == 0) break;
                        if (strcmp(pattern, de.name) == 0){
                            printf("%s\n", buffer);
                        }
                        find(buffer, pattern);
                        break;
                    case T_FILE:
                        if (strcmp(pattern, de.name) == 0) {
                            printf("%s\n", buffer);
                        }
                        break;
                }
                p = o;
            }
            break;
        default:
            fprintf(2, "find: path must be directory %s\n", dir_path);
            break;
    }

    close(fd);
    return;
}
