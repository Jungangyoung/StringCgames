#ifndef CREATURE_H
#define CREATURE_H

#define PLAYER_VIS_RANGE 3.5
#define MONSTER_VIS_RANGE 5.5

typedef struct Creature Creature;
struct Creature {
    char symbol;
    char* name;
    short color;
    char* attack_verb;
    int y;
    int x;    
    ItemVector* inventory;
};

//MONSTERS
#define MONSY (Creature) {'&', "monsy", 14, "bite", 0, 0, 0}
#define YASHA (Creature) {'y', "yasha", 14, "shout", 0, 0, 0}
#define TENSHIN (Creature) {'T', "tenshin", 14, "skyray", 0, 0, 0}

#define CREATURE_CATALOG (Creature[]) {MONSY, YASHA, TENSHIN}

typedef struct CreatureVector CreatureVector;
struct CreatureVector {
    Creature* creatures;
    int count;
};

bool attempt_move(Creature*, int dy, int dx);
bool pick_up_item(Creature* c);
void open_inventory(Creature* c);

CreatureVector* creature_vector_create(void);
void creature_vector_destory(CreatureVector*);
void creature_add(CreatureVector*, Creature);
void creature_remove(CreatureVector*, int index);

bool monster_at(int y, int x);
void monsters_move();

#endif