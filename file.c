#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_SIZE 10
#define COMMUNE_SIZE 50
#define DAIRA_SIZE 50
#define WILAYA_CODE_SIZE 5
#define WILAYA_NAME_SIZE 50

typedef struct RECORD {
    char id[ID_SIZE];
    char commune[COMMUNE_SIZE];
    char daira[DAIRA_SIZE];
    char wilaya_code[WILAYA_CODE_SIZE];
    char wilaya_name[WILAYA_NAME_SIZE];
} record;

// 4. Header and File Statistics [cite: 34, 37]
void displayStatistics(char* filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return;

    record r;
    int count = 0;
    int minID = 99999, maxID = -1;

    while (fread(&r, sizeof(record), 1, f)) {
        int currentID = atoi(r.id);
        if (currentID < minID) minID = currentID;
        if (currentID > maxID) maxID = currentID;
        count++;
    }

    fseek(f, 0, SEEK_END);
    long fileSize = ftell(f);

    printf("\nFile: %s\n- Records: %d\n- ID Range: [%d, %d]\n- Size: %ld bytes\n", 
            filename, count, (count ? minID : 0), (count ? maxID : 0), fileSize);
    fclose(f);
}

// 1. Fragmentation by City Number [cite: 20, 23]
void fragmentByCityID(char* mainFile) {
    FILE *src = fopen(mainFile, "rb");
    if (!src) return;

    record r;
    while (fread(&r, sizeof(record), 1, src)) {
        char outName[20];
        sprintf(outName, "city_%s.bin", r.id);
        FILE *dest = fopen(outName, "ab"); // Append if exists
        fwrite(&r, sizeof(record), 1, dest);
        fclose(dest);
    }
    fclose(src);
}

// 2. Fragmentation by First Letter [cite: 25, 28]
void fragmentByFirstLetter(char* mainFile) {
    FILE *src = fopen(mainFile, "rb");
    if (!src) return;

    record r;
    while (fread(&r, sizeof(record), 1, src)) {
        char outName[10];
        sprintf(outName, "%c.bin", r.commune[0]);
        FILE *dest = fopen(outName, "ab");
        fwrite(&r, sizeof(record), 1, dest);
        fclose(dest);
    }
    fclose(src);
}

// 3. Fragmentation by ID Ranges (0-99, 100-199, etc.) [cite: 29, 32]
void fragmentByIDRange(char* mainFile) {
    FILE *src = fopen(mainFile, "rb");
    if (!src) return;

    record r;
    while (fread(&r, sizeof(record), 1, src)) {
        int idVal = atoi(r.id);
        int rangeStart = (idVal / 100) * 100;
        int rangeEnd = rangeStart + 99;
        
        char outName[30];
        sprintf(outName, "range_%d_%d.bin", rangeStart, rangeEnd);
        FILE *dest = fopen(outName, "ab");
        fwrite(&r, sizeof(record), 1, dest);
        fclose(dest);
    }
    fclose(src);
}

int main() {
    char* filename = "algerian_cities.bin";
    
    // Call the fragmentation functions [cite: 41]
    fragmentByCityID(filename);
    fragmentByFirstLetter(filename);
    fragmentByIDRange(filename);
    
    // Display stats for an example output file [cite: 42]
    displayStatistics("A.bin");

    return 0;
}