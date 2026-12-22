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
    int max_attack;
    int armorclass;
    int maxhp;
    int hp;//full: hitpoints
    int thac0;
    int y;
    int x;    
    ItemVector* inventory;
    magic_type effect;
    int effect_duration;
};

//MONSTERS
#define MONSY (Creature) {'&', "monsy", PLAYER_TILE, "bites", 3, 4, 2, 2, 20, 0, 0, 0}
#define YASHA (Creature) {'y', "yasha", PLAYER_TILE, "shouts to", 6, 10, 5, 5, 20, 0, 0, 0}
#define TENSHIN (Creature) {'T', "tenshin", PLAYER_TILE, "summon a skyray to hit", 4, 6, 4, 4, 20, 0, 0, 0}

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

bool player_at(int y, int x);
int monster_at(CreatureVector* vec, int y, int x);
void monsters_move();

#endif