
#define 

typedef struct Tile Tile;
struct Tile {
	char symbol;
	bool walkable;
	bool transparent;
};

typedef struct Level Level;
struct level {
	Tile** map;
	// monsters, items, etc
};

Level* level_init(void);
void level_destory(Level*);
