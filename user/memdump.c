#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data, int len);
void _is_valid_acess(uint bytes, uint64 base_ptr, uint64 max_addr, char fmt);
uint64 _parse_string(uint bytes, uint64 base_ptr);

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("Example 1:\n");
        int a[2] = {61810, 2026};
        memdump("ii", (char *)a, sizeof(a));

        printf("Example 2:\n");
        memdump("S", "a string", sizeof("a string"));

        printf("Example 3:\n");
        char *s = "another";
        memdump("s", (char *)&s, sizeof(s));

        struct sss {
            char *ptr;
            int   num1;
            short num2;
            char  byte;
            char  bytes[8];
        } example;

        example.ptr = "hello";
        example.num1 = 1819438967;
        example.num2 = 100;
        example.byte = 'z';
        strcpy(example.bytes, "xyzzy");

        printf("Example 4:\n");
        memdump("pihcS", (char *)&example, sizeof(example));

        printf("Example 5:\n");
        memdump("sccccc", (char *)&example, sizeof(example));
    } else if (argc == 2) {
        // format in argv[1], up to 512 bytes of data from standard input.
        char data[512];
        int  n = 0;
        memset(data, '\0', sizeof(data));
        while (n < sizeof(data)) {
            int nn = read(0, data + n, sizeof(data) - n);
            if (nn <= 0) break;
            n += nn;
        }
        memdump(argv[1], data, n);
    } else {
        printf("Usage: memdump [format]\n");
        exit(1);
    }
    exit(0);
}

void memdump(char *fmt, char *data, int len) {
    int fmt_len = strlen(fmt);
    uint64 base_ptr = (uint64)data;
    uint64 max_addr = base_ptr + len;

    for (int i = 0; i < fmt_len && base_ptr <= max_addr; i++){
        switch (fmt[i]) {
            case 'i':
                // TODO: check if this need to be inclusive, don't think so since 0 base indexing
                _is_valid_acess(4, base_ptr, max_addr, 'i');
                uint32 num_i = (uint32)_parse_string(4, base_ptr);
                base_ptr += 4;
                printf("%d\n", num_i);
                break;
            case 'p':
                _is_valid_acess(8, base_ptr, max_addr, 'p');
                uint64 num_p = (uint64)_parse_string(8, base_ptr);
                base_ptr += 8;
                printf("%lx\n", num_p);
                break;
            case 'h':
                _is_valid_acess(2, base_ptr, max_addr, 'h');
                uint16 num_h = (uint16)_parse_string(2, base_ptr);
                base_ptr += 2;
                printf("%d\n", num_h);
                break;
            case 'c':
                _is_valid_acess(1, base_ptr, max_addr, 'c');
                uint8 num_c = (uint8)_parse_string(1, base_ptr);
                base_ptr += 1;
                printf("%c\n", num_c);
                break;
            case 's':
                _is_valid_acess(8, base_ptr, max_addr, 's');
                uint64 num_s = (uint64)_parse_string(8, base_ptr);
                base_ptr += 8;
                printf("%s\n", (char *)num_s);
                break;
            case 'S': {
                char buffer[max_addr - base_ptr + 1]; 
                buffer[max_addr - base_ptr] = '\0';
                memcpy(buffer, (char *)base_ptr, max_addr - base_ptr);
                printf("%s\n", buffer);
                base_ptr = max_addr;
                break;
                }
            default:
                printf("memdump: invalid fmt %c\n", fmt[i]);
                exit(1);
        }
    }
}

void _is_valid_acess(uint bytes, uint64 base_ptr, uint64 max_addr, char fmt){
    if (base_ptr + bytes > max_addr){
        printf("memdump: not enough data for '%c'\n", fmt);
        exit(1);
    }
}

uint64 _parse_string(uint bytes, uint64 base_ptr){
    uint64 ptr;
    memcpy(&ptr, (char *)base_ptr, bytes);
    return ptr;
}

