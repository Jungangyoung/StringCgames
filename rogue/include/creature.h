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
    int xp;// for player is his/her xp, for monster is the xp it values.
    int level;
    int y;
    int x;    
    ItemVector* inventory;
    magic_type effect;
    int effect_duration;
};

//MONSTERS
//animal
#define MONSY (Creature) {'&', "monsy", PLAYER_TILE, "bites", 2, 4, 2, 2, 20, 200, 0, 0, 0, 0}
#define ROBBY (Creature) {'#', "robby", PLAYER_TILE, "scratches", 4, 4, 4, 4, 20, 400, 0, 0, 0, 0}
#define LIONY (Creature) {'@', "liony", PLAYER_TILE, "claws", 6, 6, 5, 5, 20, 800, 0, 0, 0, 0}
#define SNAKY (Creature) {'=', "snaky", PLAYER_TILE, "bites", 8, 6, 7, 7, 20, 1600, 0, 0, 0, 0}
#define BEATY (Creature) {'-', "beaty", PLAYER_TILE, "mauls", 10, 9, 10, 10, 20, 3200, 0, 0, 0, 0}
//godlike
#define YASHA (Creature) {'y', "yasha", PLAYER_TILE, "hits", 6, 8, 5, 5, 20, 200, 0, 0, 0, 0}
#define ROCHA (Creature) {'r', "rocha", PLAYER_TILE, "slashes", 7, 9, 7, 7, 20, 400, 0, 0, 0, 0}
#define NEZHA (Creature) {'n', "nezha", PLAYER_TILE, "stabs", 8, 10, 9, 9, 20, 800, 0, 0, 0, 0}
#define JOMMA (Creature) {'j', "jomma", PLAYER_TILE, "whacks", 9, 11, 11, 11, 20, 1600, 0, 0, 0, 0}
#define KARMA (Creature) {'k', "karma", PLAYER_TILE, "smites", 10, 12, 13, 13, 20, 3200, 0, 0, 0, 0}
//god
#define TENSHIN (Creature) {'T', "tenshin", PLAYER_TILE, "summons a skyray to penetrate", 4, 6, 2, 2, 20, 200, 0, 0, 0}
#define LARSHIN (Creature) {'L', "larshin", PLAYER_TILE, "creates slimes to trap", 5, 6, 3, 3, 20, 400, 0, 0, 0}
#define MONSHIN (Creature) {'M', "monshin", PLAYER_TILE, "stomps heet to let ground quake against", 6, 6, 4, 4, 20, 800, 0, 0, 0}
#define ZENSHIN (Creature) {'Z', "zenshin", PLAYER_TILE, "points fingers to", 7, 6, 5, 5, 20, 1600, 0, 0, 0}
#define AKUSHIN (Creature) {'A', "akushin", PLAYER_TILE, "makes hurricane to", 8, 6, 6, 6, 20, 3200, 0, 0, 0}

//BOSSY
#define QOMNIPOTENT (Creature) {'Q', "qomnipotent", PLAYER_TILE, "dooms", 12, 7, 30, 30, 20, 6400, 0, 0, 0, 0}

#define CREATURE_CATALOG (Creature*[]) {\
(Creature[]) {MONSY, YASHA, TENSHIN},\
(Creature[]) {ROBBY, ROCHA, LARSHIN},\
(Creature[]) {LIONY, NEZHA, MONSHIN},\
(Creature[]) {SNAKY, JOMMA, ZENSHIN},\
(Creature[]) {BEATY, KARMA, AKUSHIN},\
}

typedef struct CreatureVector CreatureVector;
struct CreatureVector {
    Creature* creatures;
    int count;
};

bool attempt_move(Creature*, int dy, int dx);
bool pick_up_item(Creature* c);
void open_inventory(Creature* c);

CreatureVector* creature_vector_create(void);
void creature_vector_destroy(CreatureVector*);
void creature_add(CreatureVector*, Creature);
void creature_remove(CreatureVector*, int index);

bool player_at(int y, int x);
int monster_at(CreatureVector* vec, int y, int x);
void monsters_move();

void add_xp(int xp);

#endif