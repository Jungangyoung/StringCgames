#ifndef ITEM_H
#define ITEM_H

#define ITEM_MAX_IN_VECTOR 21

typedef enum item_type item_type;
enum item_type { WEAPON, ARMOR, NON_EQUIPPABLE };
typedef enum magic_type magic_type;
enum magic_type { NONE, HEAL, TELEPORT, LIGHT, MAPPING, INVISIBILITY, STRENGTH };

typedef struct Item Item;
struct Item {
	char symbol;
	char* name;
	short color;
	item_type type;
	magic_type magic;
	int power;
	bool equipped;
};

#define DAGGER (Item) {'[', "dagger", CP_GRAY, WEAPON, NONE, 4, false}
#define HAND_AXE (Item) {']', "hand axe", CP_GRAY, WEAPON, NONE, 5, false}
#define SPEAR (Item) {'_', "spear", CP_GRAY, WEAPON, NONE, 6, false}
#define SHORTSWORD (Item) {'|', "shortsword", CP_GRAY, WEAPON, NONE, 8, false}
#define LONGSWORD (Item) {'/', "longsword", CP_GRAY, WEAPON, NONE, 10, false}

#define CLOAK (Item) {')', "cloak", CP_GRAY, ARMOR, NONE, 2, false}
#define LEATHER_ARMOR (Item) {'(', "leather armor", CP_GRAY, ARMOR, NONE, 4, false}
#define RING_MAIL (Item) {'}', "ring mail", CP_GRAY, ARMOR, NONE, 6, false}
#define CHAIN_MAIL (Item) {'{', "chain mail", CP_GRAY, ARMOR, NONE, 8, false}
#define PLATE_MAIL (Item) {'3', "plate mail", CP_GRAY, ARMOR, NONE, 9, false}

#define SCROLL_TELEPORT (Item) {'?', "scroll of teleport", CP_BULU, NON_EQUIPPABLE, TELEPORT, false}
#define SCROLL_LIGHT (Item) {'$', "scroll of light", CP_BULU, NON_EQUIPPABLE, LIGHT, false}
#define SCROLL_MAPPING (Item) {'~', "scroll of mapping", CP_BULU, NON_EQUIPPABLE, MAPPING, false}
#define POTION_HEALING (Item) {'+', "potion of healing", CP_BULU, NON_EQUIPPABLE, HEAL, false}
#define POTION_INVISIBILITY (Item) {'"', "potion of invisibility", CP_BULU, NON_EQUIPPABLE, INVISIBILITY, false}
#define POTION_STRENGTH (Item) {'!', "potion of strength", CP_BULU, NON_EQUIPPABLE, STRENGTH, false}

#define PEARL_OF_LIGHT (Item) {'*', "Pearl of Light", CP_BULU, NON_EQUIPPABLE, NONE, 0, false}

#define ITEMCATALOG (Item*[]) { \
	(Item[]) { DAGGER, DAGGER, DAGGER, HAND_AXE, CLOAK, CLOAK, LEATHER_ARMOR, POTION_INVISIBILITY, POTION_HEALING, SCROLL_MAPPING }, \
	(Item[]) { DAGGER, HAND_AXE, HAND_AXE, SPEAR, LEATHER_ARMOR, LEATHER_ARMOR, RING_MAIL, POTION_STRENGTH, POTION_HEALING, SCROLL_TELEPORT }, \
	(Item[]) { HAND_AXE, SPEAR, SPEAR, SHORTSWORD, RING_MAIL, RING_MAIL, LEATHER_ARMOR, SCROLL_TELEPORT, POTION_HEALING, POTION_INVISIBILITY }, \
	(Item[]) { SHORTSWORD, SHORTSWORD, SHORTSWORD, LONGSWORD, CHAIN_MAIL, CHAIN_MAIL, RING_MAIL, POTION_STRENGTH, POTION_STRENGTH, SCROLL_MAPPING }, \
	(Item[]) { LONGSWORD, LONGSWORD, LONGSWORD, SHORTSWORD, PLATE_MAIL, PLATE_MAIL, CHAIN_MAIL, POTION_STRENGTH, POTION_HEALING, POTION_HEALING }, \
}

// a variable-length collection of items
typedef struct ItemVector ItemVector;
struct ItemVector {
	Item* items;
	int count;
};

//functions
ItemVector* item_vector_create(void);
void item_vector_destroy(ItemVector*);
bool item_add(ItemVector*, Item);
bool item_remove(ItemVector*, int index);

#endif