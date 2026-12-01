#include <stdio.h>
#include <string.h>

void print_file(const char *path, int show_nums, int *line_num) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        char err_msg[256];
        snprintf(err_msg, sizeof(err_msg), "File neeh ued aldaa garlaa (%s)", path);
        perror(err_msg);
        return;
    }
    int is_new_line = 1;
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (show_nums && is_new_line) {
            printf("%6d\t", *line_num);
            (*line_num)++;
            is_new_line = 0;
        }
        putchar(ch);
        if (ch == '\n') {
            is_new_line = 1;
        }
    }

    fclose(file);

}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Filee zaaj uguuch: ./muur <файл>\n");
        return 1;
    }

    int show_nums = 0;
    int start_index = 1;
    int line_num = 1;

    if (strcmp(argv[1], "-n") == 0 && argc > 2) {
        show_nums = 1;
        start_index = 2;
    }

    for (int i = start_index; i < argc; i++) {
        print_file(argv[i], show_nums, &line_num);
    }

    return 0;
}
