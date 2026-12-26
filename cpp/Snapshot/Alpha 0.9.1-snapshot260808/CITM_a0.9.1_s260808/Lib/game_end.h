#ifndef GAME_END_H
#define GAME_END_H

extern int the_end[MAXN_SIZE][MAXN_SIZE], end_portal_status;
extern int enderman_sum;
extern MobData enderman[MAXN_MOB];

extern map<int, char> num_to_char_print_map_end;
extern map<int, int> block_color_end;
extern map<string, int> block_end;

enum blocks_end {
    END_STONE = 0,
    END_VOID = 1,
    END_PLAYER = 2,
    END_CRYSTAL = 3,
    ENDERMAN_5 = 4,
    ENDERMAN_4 = 5,
    ENDERMAN_3 = 6,
    ENDERMAN_2 = 7,
    ENDERMAN_1 = 8,
    ENDER_CHEST = 9,
    OBSIDIAN = 10
};

int end_block_check(int end_x, int end_y);
void game_end(int regeneration);

#endif
