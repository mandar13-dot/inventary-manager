#ifndef INVENTORY_H
#define INVENTORY_H

#ifdef __cplusplus
extern "C" {
#endif

// Item structure as per requirements
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
    int is_deleted; // 0 = active, 1 = deleted
} Item;

// C Backend Function Prototypes
int add_item(const Item item);
int get_item(int id, Item *out_item);
int update_item(int id, const Item updated);
int delete_item(int id);
int list_items(Item *buffer, int max_items);

#ifdef __cplusplus
}
#endif

#endif
