#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>

#define CountOfFiles 2048

typedef struct flag {
    int b;
    int e;
    int n;
    int s;
    int t;
    int v;
} flag_type;

int flag_parser(int argc, char *argv[], flag_type *flag);
int read_file(char *argv[], flag_type *flag);

int main(int argc, char *argv[]) {
    int error = 1; //Для кода ошибки по умолчанию
    flag_type flag = { //обнуляем для корректности работы флагов
        .b = 0,
        .e = 0,
        .n = 0,
        .s = 0,
        .t = 0,
        .v = 0,
    };
    error = flag_parser(argc, argv, &flag); // Если получит хоть что-то, то замена ошибки на результат.
    //if (flag.v) { //При флаге v отключить e и t
        //flag.e = flag.t = 0;
    //} Разобраться с необходимости флагов
    if (flag.b == 1) {
        flag.n = 0;
    }

    while (optind < argc) { // Для чтения нескольких файлов
        error = read_file(argv, &flag);
        optind++;
    }
    return error; //Возврат результата или ошибку
}

int flag_parser(int argc, char *argv[], flag_type *flag) {
    int c; // хранение флагов
    int ret = 0; //ret=return
    int index = 0; //Опции 
    static struct option options[] = { // Массив из опций
        {"number-nonblank", 0, 0, 'b'},
        {"number", 0, 0, 'n'},
        {"squeeze-blank", 0, 0, 's'},
        {0, 0, 0, 0},
    };

    while ((c = getopt_long(argc, argv, "bEnsTvet", options, &index)) != -1) {
        switch (c) {
        case 'b':
            flag->b = 1;
            break;

        case 'e':
            flag->e = 1;
            flag->v = 1;
            break;

        case 'n':
            flag->n = 1;
            break;

        case 's':
            flag->s = 1;
            break;

        case 't':
            flag->t = 1;
            flag->v = 1;
            break;

        case 'v':
            flag->v = 1;
            break;

        case 'E':
            flag->e = 1;
            break;

        case 'T':
            flag->t = 1;
            break;

        case '?':
            ret = -1; //На случай если нет или неверный флаг
            break;
        }
    }
    return ret;
}

int read_file(char *argv[], flag_type *flag) {
    FILE *file;
    int ret = 0;

    file = fopen(argv[optind], "r");

    if (file != NULL) {
        int str_count = 1; //Всего строк (почему он не может быть пустым)
        int empty_str_count = 0; //подсчет пустых строк
        int last_sym = '\n';

        while (1) {
            int cur_c = fgetc(file); //проверка на текущий символ
            if (cur_c == EOF) {
                break;
            }
            if (flag->s && cur_c == '\n' && last_sym == '\n') { // для флага s (текущий и последний)
                empty_str_count++;
                if (empty_str_count > 1) {
                    continue;
                }
            } else {
                empty_str_count = 0;
            }
            if (last_sym == '\n' && ((flag->b && cur_c != '\n') || flag->n)) { // флаг b номер строки
                printf("%6d\t", str_count++);
            }
            if (flag->t && cur_c == '\t') { //
                printf("^");
                cur_c = 'I';
            }
            if (flag->e && cur_c == '\n') {
                printf("$");
            }
            if (flag->v) {
                if ((cur_c >= 0 && cur_c < 9) || (cur_c > 10 && cur_c < 32)) {
                printf("^");
                cur_c += 64;
                }
            }
            printf("%c", cur_c);
            last_sym = cur_c;
        }
        fclose(file);
    } else {
        ret = -1;
    }
    return ret;
}
