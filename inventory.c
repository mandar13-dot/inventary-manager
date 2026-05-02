#include "inventory.h"
#include <stdio.h>
#include <string.h>

const char* FILENAME = "inventory.dat";

int add_item(const Item item) {
    FILE *f = fopen(FILENAME, "ab");
    if (!f) return 0;
    fwrite(&item, sizeof(Item), 1, f);
    fclose(f);
    return 1;
}

int get_item(int id, Item *out_item) {
    FILE *f = fopen(FILENAME, "rb");
    if (!f) return 0;
    Item temp;
    while (fread(&temp, sizeof(Item), 1, f)) {
        if (temp.id == id && temp.is_deleted == 0) {
            *out_item = temp;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int update_item(int id, const Item updated) {
    FILE *f = fopen(FILENAME, "rb+");
    if (!f) return 0;
    Item temp;
    int found = 0;
    while (fread(&temp, sizeof(Item), 1, f)) {
        if (temp.id == id) {
            fseek(f, -sizeof(Item), SEEK_CUR);
            fwrite(&updated, sizeof(Item), 1, f);
            found = 1;
            break;
        }
    }
    fclose(f);
    return found;
}

int delete_item(int id) {
    FILE *f = fopen(FILENAME, "rb+");
    if (!f) return 0;
    Item temp;
    int found = 0;
    while (fread(&temp, sizeof(Item), 1, f)) {
        if (temp.id == id) {
            temp.is_deleted = 1; // Soft delete requirement
            fseek(f, -sizeof(Item), SEEK_CUR);
            fwrite(&temp, sizeof(Item), 1, f);
            found = 1;
            break;
        }
    }
    fclose(f);
    return found;
}

int list_items(Item *buffer, int max_items) {
    FILE *f = fopen(FILENAME, "rb");
    if (!f) return 0;
    int count = 0;
    Item temp;
    while (fread(&temp, sizeof(Item), 1, f) && count < max_items) {
        // Items marked is_deleted=1 must not appear in list
        if (temp.is_deleted == 0) {
            buffer[count++] = temp;
        }
    }
    fclose(f);
    return count;
}
