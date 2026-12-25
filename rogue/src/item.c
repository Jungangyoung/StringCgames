//#define _CRTDBG_MAP_ALLOC
#include "game.h"


ItemVector* item_vector_create(void) {

	ItemVector* vec = calloc(1, sizeof(ItemVector));

	if (vec == NULL)
		return NULL;

	vec->items = calloc(ITEM_MAX_IN_VECTOR, sizeof(Item));

	if (vec->items == NULL) {
		free(vec);
		return NULL;
	}

	return vec;
}

void item_vector_destroy(ItemVector* vec) {

	if (vec == NULL)
		return;

	free(vec->items);
	free(vec);
}


bool item_add(ItemVector* vec, Item item) {
	if (vec->count >= ITEM_MAX_IN_VECTOR) {
		return false;// could not add another item
	} else {
		vec->items[vec->count] = item;
		vec->count += 1;
		return true;
	}
}
bool item_remove(ItemVector* vec, int index) {
	if (vec->count < 0) {
		return false;
	}
	else {
		for (int i = index; i < vec->count - 1; ++i) {
			// move all items left
			vec->items[i] = vec->items[i + 1];
		}
		vec->count -= 1;
		return true;
	}
}
