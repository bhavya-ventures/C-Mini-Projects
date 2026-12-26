#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    unsigned char ch;
    int freq;
    struct Node *left, *right;
} Node;

char codes[256][256];

Node* newNode(unsigned char ch, int freq, Node *l, Node *r) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->ch = ch; n->freq = freq; n->left = l; n->right = r;
    return n;
}

Node* buildTree(int freq[]) {
    Node *nodes[256];
    int count = 0;
    for (int i = 0; i < 256; i++)
        if (freq[i] > 0) nodes[count++] = newNode(i, freq[i], NULL, NULL);

    if (count == 0) return NULL;
    if (count == 1) return newNode(0, freq[nodes[0]->ch], nodes[0], NULL);

    while (count > 1) {
        int m1 = 0, m2 = 1;
        if (nodes[m1]->freq > nodes[m2]->freq) { int t = m1; m1 = m2; m2 = t; }
        for (int i = 2; i < count; i++) {
            if (nodes[i]->freq < nodes[m1]->freq) { m2 = m1; m1 = i; }
            else if (nodes[i]->freq < nodes[m2]->freq) { m2 = i; }
        }
        Node *merged = newNode(0, nodes[m1]->freq + nodes[m2]->freq, nodes[m1], nodes[m2]);
        int hi = m1 > m2 ? m1 : m2, lo = m1 < m2 ? m1 : m2;
        nodes[lo] = merged;
        nodes[hi] = nodes[count - 1];
        count--;
    }
    return nodes[0];
}

void makeCodes(Node *root, char *code, int depth) {
    if (!root) return;
    if (!root->left && !root->right) {
        code[depth] = '\0';
        strcpy(codes[root->ch], depth == 0 ? "0" : code);
        return;
    }
    if (root->left)  { code[depth] = '0'; makeCodes(root->left, code, depth + 1); }
    if (root->right) { code[depth] = '1'; makeCodes(root->right, code, depth + 1); }
}

void compress(char *input, char *output) {
    FILE *in = fopen(input, "rb");
    if (!in) { printf("File not found!\n"); return; }

    int freq[256] = {0};
    long total = 0;
    int ch;
    while ((ch = fgetc(in)) != EOF) { freq[ch]++; total++; }

    Node *root = buildTree(freq);
    char code[256];
    makeCodes(root, code, 0);

    printf("\nHuffman Codes:\n");
    for (int i = 0; i < 256; i++)
        if (freq[i] > 0) printf("'%c' freq=%d code=%s\n", i, freq[i], codes[i]);

    FILE *out = fopen(output, "wb");
    fwrite(freq, sizeof(int), 256, out);
    fwrite(&total, sizeof(long), 1, out);

    rewind(in);
    unsigned char buffer = 0;
    int bits = 0;
    long compressedBits = 0;
    while ((ch = fgetc(in)) != EOF) {
        for (int i = 0; codes[ch][i]; i++) {
            buffer = (buffer << 1) | (codes[ch][i] - '0');
            bits++; compressedBits++;
            if (bits == 8) { fputc(buffer, out); buffer = 0; bits = 0; }
        }
    }
    if (bits > 0) { buffer <<= (8 - bits); fputc(buffer, out); }

    fclose(in); fclose(out);
    printf("Compressed successfully!\n");
    printf("Original: %ld bytes, Data after Huffman: %ld bytes approx\n",
           total, (compressedBits + 7) / 8);
}

void decompress(char *input, char *output) {
    FILE *in = fopen(input, "rb");
    if (!in) { printf("File not found!\n"); return; }

    int freq[256];
    long total;
    fread(freq, sizeof(int), 256, in);
    fread(&total, sizeof(long), 1, in);

    Node *root = buildTree(freq);
    FILE *out = fopen(output, "wb");

    Node *curr = root;
    long written = 0;
    int byte;
    while (written < total && (byte = fgetc(in)) != EOF) {
        for (int i = 7; i >= 0 && written < total; i--) {
            int bit = (byte >> i) & 1;
            curr = bit ? curr->right : curr->left;
            if (curr && !curr->left && !curr->right) {
                fputc(curr->ch, out);
                written++;
                curr = root;
            }
        }
    }
    fclose(in); fclose(out);
    printf("Decompressed successfully!\n");
}

int main() {
    int choice;
    char input[100], output[100];
    while (1) {
        printf("\n--- Huffman Compressor ---\n");
        printf("1. Compress\n2. Decompress\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);
        if (choice == 3) break;
        printf("Enter input file: ");  scanf("%s", input);
        printf("Enter output file: "); scanf("%s", output);
        if (choice == 1) compress(input, output);
        else if (choice == 2) decompress(input, output);
        else printf("Invalid choice!\n");
    }
    return 0;
}