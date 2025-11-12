#include <stdio.h>
#include <ctype.h>
#include <windows.h>
int main() {

    SetConsoleCP(65001);   
    SetConsoleOutputCP(65001); 

    FILE *in, *out;
    int digits[10] = {0};
    char ch;

    
    in = fopen("text.txt", "r");
    if (in == NULL) {
        printf("не удалось открыть text.txt\n");
        return 1;
    }


    while ((ch = fgetc(in)) != EOF) {
        if (isdigit(ch)) {
            digits[ch - '0'] = 1;
        }
    }
    fclose(in);

 
    int missing_exists = 0;
    for (int i = 0; i < 10; i++) {
        if (digits[i] == 0) {
            missing_exists = 1;
            break;
        }
    }

    out = fopen("output.txt", "w");
    if (out == NULL) {
        printf("не удалось создать output.txt\n");
        return 1;
    }

    if (!missing_exists) {
        fprintf(out, "-1\n");
        fclose(out);
        return 0;
    }

    int first = -1;

    for (int i = 1; i <= 9; i++) {
        if (digits[i] == 0) {
            first = i;
            fprintf(out, "%d", i);
            break;
        }
    }

    if (first == -1 && digits[0] == 0) {
        fprintf(out, "0");
        fclose(out);
        printf("Результат записан в output.txt\n");
        return 0;
    }

    for (int i = 0; i <= 9; i++) {
        if (digits[i] == 0 && i != first) {
            fprintf(out, "%d", i);
        }
    }

    fclose(out);
    printf("Результат записан в output.txt\n");
    return 0;
}
