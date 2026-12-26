#include <stdio.h>

void compress(char *inputFile, char *outputFile) {
    FILE *in = fopen(inputFile, "r");
    FILE *out = fopen(outputFile, "w");
    if (in == NULL) {
        printf("File not found!\n");
        return;
    }
    char ch, prev;
    int count = 1;
    long originalSize = 0, compressedSize = 0;

    prev = fgetc(in);
    if (prev == EOF) { fclose(in); fclose(out); return; }
    originalSize++;

    while ((ch = fgetc(in)) != EOF) {
        originalSize++;
        if (ch == prev) {
            count++;
        } else {
            compressedSize += fprintf(out, "%c%d", prev, count);
            prev = ch;
            count = 1;
        }
    }
    compressedSize += fprintf(out, "%c%d", prev, count);

    fclose(in);
    fclose(out);

    printf("Compressed successfully!\n");
    printf("Original Size: %ld bytes\n", originalSize);
    printf("Compressed Size: %ld bytes\n", compressedSize);
    if (originalSize > 0)
        printf("Space Saved: %.2f%%\n", (1 - (float)compressedSize / originalSize) * 100);
}

void decompress(char *inputFile, char *outputFile) {
    FILE *in = fopen(inputFile, "r");
    FILE *out = fopen(outputFile, "w");
    if (in == NULL) {
        printf("File not found!\n");
        return;
    }
    char ch;
    int count, i;
    while (fscanf(in, "%c%d", &ch, &count) == 2) {
        for (i = 0; i < count; i++) {
            fputc(ch, out);
        }
    }
    fclose(in);
    fclose(out);
    printf("Decompressed successfully!\n");
}

int main() {
    int choice;
    char input[100], output[100];

    while (1) {
        printf("\n--- File Compressor ---\n");
        printf("1. Compress File\n");
        printf("2. Decompress File\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 3) break;

        printf("Enter input file name: ");
        scanf("%s", input);
        printf("Enter output file name: ");
        scanf("%s", output);

        if (choice == 1)
            compress(input, output);
        else if (choice == 2)
            decompress(input, output);
        else
            printf("Invalid choice!\n");
    }
    return 0;
}