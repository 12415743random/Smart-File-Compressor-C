#include <stdio.h>
#include <string.h>

#define MAX_IN 1000
#define MAX_OUT 2048

char DICT[6][10] = {"return", "printf", "while", "int", "the", "and"};


void encRLE(char in[], char out[]) {
    int k = 0;
    int n = strlen(in);
    out[k++] = 'R';

    for (int i = 0; i < n; i++) {
        int count = 1;
        while (i + 1 < n && in[i] == in[i + 1] && count < 9) {
            count++;
            i++;
        }
        out[k++] = count + '0';
        out[k++] = in[i];
    }
    out[k] = '\0';
}


void encDict(char in[], char out[]) {
    int k = 0;
    int i = 0;
    int n = strlen(in);
    out[k++] = 'D';

    while (i < n) {
        int matched = 0;
        for (int d = 0; d < 6; d++) {
            int len = strlen(DICT[d]);
            char word[10];
            int j = 0;
            while (j < len && (i + j) < n) {
                word[j] = in[i + j];
                j++;
            }
            word[j] = '\0';

            if (strcmp(word, DICT[d]) == 0) {
                out[k++] = '~';
                out[k++] = d + '0';
                i += len;
                matched = 1;
                break;
            }
        }
        if (matched == 0) {
            out[k++] = in[i++];
        }
    }
    out[k] = '\0';
}


void encSpace(char in[], char out[]) {
    int k = 0;
    int n = strlen(in);
    out[k++] = 'B';

    for (int i = 0; i < n; i++) {
        if (in[i] == ' ' && in[i + 1] == ' ') {
            int count = 1;
            while (i + 1 < n && in[i + 1] == ' ' && count < 9) {
                count++;
                i++;
            }
            out[k++] = '^';
            out[k++] = count + '0';
        } else {
            out[k++] = in[i];
        }
    }
    out[k] = '\0';
}


void encPair(char in[], char out[]) {
    int k = 0;
    int i = 0;
    int n = strlen(in);
    out[k++] = 'V';

    while (i < n) {
        int count = 1;
        while (i + 2 * count + 1 < n && in[i] == in[i + 2 * count] &&
               in[i + 1] == in[i + 2 * count + 1] && count < 9) {
            count++;
        }
        if (count > 1) {
            out[k++] = '#';
            out[k++] = count + '0';
            out[k++] = in[i];
            out[k++] = in[i + 1];
            i += 2 * count;
        } else {
            out[k++] = in[i++];
        }
    }
    out[k] = '\0';
}


void encRaw(char in[], char out[]) {
    out[0] = 'N';
    strcpy(out + 1, in);
}


void encAuto(char in[], char best[]) {
    char c[5][MAX_OUT];
    encRLE(in, c[0]);
    encDict(in, c[1]);
    encSpace(in, c[2]);
    encPair(in, c[3]);
    encRaw(in, c[4]);

    strcpy(best, c[4]);
    for (int i = 0; i < 4; i++) {
        if (strlen(c[i]) < strlen(best)) {
            strcpy(best, c[i]);
        }
    }
}


void decompress(char in[], char out[]) {
    int k = 0;
    int n = strlen(in);
    if (n == 0) {
        out[0] = '\0';
        return;
    }

    char tag = in[0];
    if (tag == 'N') {
        strcpy(out, in + 1);
        return;
    }

    for (int i = 1; i < n; ) {
        if (tag == 'R' && i + 1 < n) {
            int count = in[i] - '0';
            for (int c = 0; c < count; c++) out[k++] = in[i + 1];
            i += 2;
        } else if (tag == 'D' && in[i] == '~' && i + 1 < n) {
            int d = in[i + 1] - '0';
            if (d >= 0 && d < 6) {
                strcpy(&out[k], DICT[d]);
                k += strlen(DICT[d]);
            }
            i += 2;
        } else if (tag == 'B' && in[i] == '^' && i + 1 < n) {
            int count = in[i + 1] - '0';
            for (int c = 0; c < count; c++) out[k++] = ' ';
            i += 2;
        } else if (tag == 'V' && in[i] == '#' && i + 3 < n) {
            int count = in[i + 1] - '0';
            for (int c = 0; c < count; c++) {
                out[k++] = in[i + 2];
                out[k++] = in[i + 3];
            }
            i += 4;
        } else {
            out[k++] = in[i++];
        }
    }
    out[k] = '\0';
}

int main() {
    int choice;
    char inFile[64], outFile[64], line[256], input[MAX_IN], output[MAX_OUT];

    while (1) {
        printf("\n1:RLE(R) 2:Dict(D) 3:Space(B) 4:Pair(V) 5:Raw(N) 6:Auto 7:Decompress 0:Exit\n> ");
        if (scanf("%d", &choice) != 1 || choice == 0) break;
        if (choice < 1 || choice > 7) {
            printf("Invalid choice!\n");
            continue;
        }

        printf("Input file & Output file: ");
        scanf("%s %s", inFile, outFile);

        FILE *fp = fopen(inFile, "r");
        if (fp == NULL) {
            printf("File not found!\n");
            continue;
        }
        input[0] = '\0';
        while (fgets(line, sizeof(line), fp) != NULL && strlen(input) + strlen(line) < MAX_IN - 1) {
            strcat(input, line);
        }
        fclose(fp);

        if (choice == 1) encRLE(input, output);
        else if (choice == 2) encDict(input, output);
        else if (choice == 3) encSpace(input, output);
        else if (choice == 4) encPair(input, output);
        else if (choice == 5) encRaw(input, output);
        else if (choice == 6) encAuto(input, output);
        else if (choice == 7) decompress(input, output);

        fp = fopen(outFile, "w");
        if (fp == NULL) {
            printf("Could not open output file!\n");
            continue;
        }
        fputs(output, fp);
        fclose(fp);

        if (choice == 7) {
            printf("Restored! %d bytes -> %d bytes\n", (int)strlen(input), (int)strlen(output));
        } else {
            printf("Compressed! Header='%c' | %d bytes -> %d bytes\n", output[0], (int)strlen(input), (int)strlen(output));
        }
    }
    return 0;
}