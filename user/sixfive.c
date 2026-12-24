
#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define BUFSIZ 1<<12

int is_number(char c){
    if (c >= '0' && c <= '9') return 1;
    return 0;
}

void read_file(int fd){
    int nread;
    char buffer[BUFSIZ];
    char valid_chars[8] = {' ', '-', '\r', '\t', '\n', '.', ',', '/'};

    while (1){
        nread = read(fd, buffer, BUFSIZ);
        if (nread == 0){
            break;
        } 

        if (nread < 0){
            printf("sixfive: cannot read file\n");
        }

        uint64 offset = 0;
        while (1){
            uint64 min = (uint64)buffer + (BUFSIZ);
            int curr_pst = 0;

            // get position of lowest delimiter 
            for (int i = 0; i < 8; i++){
                curr_pst = (uint64)strchr((char *)((uint64)buffer + offset), valid_chars[i]);
                if (curr_pst < min && curr_pst != 0){
                    min = curr_pst;
                }
            }
            
            if (min == (uint64)buffer + (BUFSIZ)){
                break;
            }
            
            // Traverse backwards to see if there is a number
            buffer[min - (uint64)buffer] = '\0';
            uint64 current_position = min - 1;
            while ((uint64)buffer <= current_position){
                int index = current_position - (uint64)buffer;
                if (is_number(buffer[index])){
                    current_position -= 1;
                } else {
                    current_position += 1;
                    break;
                }
            }

            if (current_position < (uint64)buffer){
                current_position = (uint64)buffer;
            }

            if (current_position != min){
                int valid_integer = atoi((char *)current_position);
                if ((valid_integer % 6 == 0 || valid_integer % 5 == 0) && valid_integer > 0){
                    printf("%d\n", valid_integer); 
                }
            }


            // Traverse forwards to see if there is a number
            current_position = min + 1;
            while (current_position < (uint64)buffer + (BUFSIZ)){
                int index = current_position - (uint64)buffer;
                if (is_number(buffer[index])){
                    current_position += 1;
                } else {
                    current_position -= 1;
                    break;
                }
            }

            if (current_position != min){
                int tmp_idx = current_position + 1 - (uint64)buffer; 
                char tmp = buffer[tmp_idx];
                buffer[tmp_idx] = '\0';

                int valid_integer = atoi((char *)current_position);
                if ((valid_integer % 6 == 0 || valid_integer % 5 == 0) && valid_integer > 0){
                    printf("%d\n", valid_integer); 

                    for (int j = min + 1; j <= current_position; j++){
                        int int_idx = j - (uint64)buffer;
                        buffer[int_idx] = '\0';
                    }

                }
                    
                offset = current_position - (uint64)buffer + 1;
                buffer[tmp_idx] = tmp;
            } else{
                offset = min - (uint64)buffer + 1;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc == 1){
        read_file(0);
    }

    int i; 
    
    for (i = 1; i < argc; i++){
        int fd; 
        if ((fd = open(argv[i], O_RDONLY)) < 0){
            printf("%s: cannot open %s\n", argv[0], argv[i]);
            exit(1);
        }
        read_file(fd);
    }

    exit(0);
}
