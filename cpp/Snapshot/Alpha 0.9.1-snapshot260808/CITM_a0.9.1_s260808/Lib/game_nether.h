#ifndef GAME_NETHER_H
#define GAME_NETHER_H

extern int nether[MAXN_SIZE][MAXN_SIZE], nether_portal_status;
extern MobData lava_zombie[MAXN_MOB], burn_skeleton[MAXN_MOB], blaze[MAXN_MOB];
extern MobData burn_arrow[MAXN_MOB], fire_charge[MAXN_MOB];

extern map<int, char> num_to_char_print_map_nether;
extern map<int, int> block_color_nether;
extern map<string, int> block_nether;

enum blocks_nether {
	NETHER_STONE = 0,
	NETHER_BRICK = 1,
	NETHER_PLAYER = 2,
	NETHER_PORTAL_NETHER = 3,
	NETHER_CHEST = 4,
	LAVA_ZOMBIE_5 = 5,
	LAVA_ZOMBIE_4 = 6,
	LAVA_ZOMBIE_3 = 7,
	LAVA_ZOMBIE_2 = 8,
	LAVA_ZOMBIE_1 = 9,
	BURN_SKELETON_5 = 10,
	BURN_SKELETON_4 = 11,
	BURN_SKELETON_3 = 12,
	BURN_SKELETON_2 = 13,
	BURN_SKELETON_1 = 14,
	BURN_ARROW = 15,
	BLAZE_5 = 16,
	BLAZE_4 = 17,
	BLAZE_3 = 18,
	BLAZE_2 = 19,
	BLAZE_1 = 20,
	FIRE_CHARGE = 21
};

int nether_block_check(int nether_x, int nether_y);
void game_nether(int regeneration);

#endif