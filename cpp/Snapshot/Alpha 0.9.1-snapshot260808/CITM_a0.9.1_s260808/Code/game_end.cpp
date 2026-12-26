#include "../Lib/game.h"
#include "../Lib/entity.h"
#include "../Lib/map.h"
#include "../Lib/ui.h"
#include "../Lib/save.h"
#include "../Lib/game_nether.h"
#include "../Lib/player.h"
#include "../Lib/game_end.h"

int the_end[MAXN_SIZE][MAXN_SIZE], end_portal_status = 0;
int enderman_sum;
MobData enderman[MAXN_MOB];

map<int, char> num_to_char_print_map_end = {
    {0, ' '},
    {1, ' '},
    {2, skin_char},
    {3, 'c'},
    {4, 'E'},
    {5, '4'},
    {6, '3'},
    {7, '2'},
    {8, '1'},
    {9, 'C'},
    {10, ' '}
};
map<int, int> block_color_end = {
    {0, 0xEF},
    {1, 0x00},
    {2, skin_color},
    {3, 0xDF},
    {4, 0x05},
    {5, 0x05},
    {6, 0x05},
    {7, 0x05},
    {8, 0x05},
    {9, 0x0E},
    {10, 0x08}
};
map<string, int> block_end = {
    {"chest:end_stone", 0},
    {"chest:end_void", 1},
    {"chest:end_player", 2},
    {"chest:end_crystal", 3},
    {"chest:enderman_5", 4},
    {"chest:enderman_4", 5},
    {"chest:enderman_3", 6},
    {"chest:enderman_2", 7},
    {"chest:enderman_1", 8},
    {"chest:ender_chest", 9},
    {"chest:obsidian", 10}
};

int end_block_check(int end_x, int end_y) {
    int end_mid;
    if (map_size % 2 == 0) end_mid = map_size / 2;
    else if (map_size % 2 == 1) end_mid = (map_size + 1) / 2;
    if (end_x == end_mid && end_y == 1) {
        return OBSIDIAN;
    } else if (end_x == 1 || end_x == map_size || end_y == 1 || end_y == map_size) {
        return END_VOID;
    } else {
        return END_STONE;
    }
}

void game_end(int regeneration) {
    system("cls");
    system("color 0A");
    printf("\n\n\n\n\n\n                                                  ");
    printf(lang["game_overworld.download_terrain"].c_str());
    Sleep(3000);
    system("cls");
    system("color 05");
    if (regeneration == 1) generate_world_end();
    while (true) {
        if (gamemode == 1) health = 20, hunger = 20;
        for (int i = 1; i <= enderman_sum; i++) {
            if (enderman[i].health == 5) the_end[enderman[i].x][enderman[i].y] = ENDERMAN_5;
            else if (enderman[i].health == 4) the_end[enderman[i].x][enderman[i].y] = ENDERMAN_4;
            else if (enderman[i].health == 3) the_end[enderman[i].x][enderman[i].y] = ENDERMAN_3;
            else if (enderman[i].health == 2) the_end[enderman[i].x][enderman[i].y] = ENDERMAN_2;
            else if (enderman[i].health == 1) the_end[enderman[i].x][enderman[i].y] = ENDERMAN_1;
        }
        if (burn_time > 0) {
            burn_time--, health--;
            statistics["damage_taken"] += 1;
            statistics["damage_dealt"] += 1;
            if (health <= 0) {
                death_message = "You were burn to death.";
            }
        }
        if (fell_void) {
            health -= 4;
            statistics["damage_taken"] += 4;
            if (health <= 0) {
                death_message = "Player fell out of the world.";
            }
        }
        if (hunger_step_summary == 10) {
            //更新饱食度
            hunger--, hunger_step_summary = 0;
            end_return = 1;
            write_game_data(0);
            end_return = 0;
        }
        if (hunger == 20) {
            health++;
            health = min(health, 20);
        }
        if (hunger == 0) {
            health--;
            statistics["damage_taken"] += 1;
            if (health <= 0) {
                death_message = "You starved to death.";
            }
        }
        if (health <= 0) {
            int death_val = player_died();
            if (death_val == 1) break; //Respawn
            else if (death_val == 2) {
                end_return = 1;
                return;
            } //Title Screen
            else if (death_val == 3) {
                end_return = 1;
                return;
            } //Hardcore Title Screen
        }
        the_end[x][y] = END_PLAYER;
        biome = 2;
        clear_screen();
        update_mobs_end();
        print_map_end();
        check_attack_end();
        char todo = getch();
        if (todo == key_binding[0] || todo == key_binding[1] || todo == key_binding[2] || todo == key_binding[3]) {
            int nxt_x = x, nxt_y = y;
            if (todo == key_binding[0]) nxt_y++, facing = 0;
            if (todo == key_binding[1]) nxt_x++, facing = 1;
            if (todo == key_binding[2]) nxt_y--, facing = 2;
            if (todo == key_binding[3]) nxt_x--, facing = 3;
            if (in(nxt_x, nxt_y) && (the_end[nxt_x][nxt_y] == END_STONE || the_end[nxt_x][nxt_y] == OBSIDIAN || the_end[
                                         nxt_x][nxt_y] == END_VOID) && !fell_void) {
                if (the_end[nxt_x][nxt_y] == END_VOID) {
                    fell_void = true;
                    health -= 4;
                    statistics["damage_taken"] += 4;
                    if (health <= 0) {
                        death_message = "Player fell out of the world.";
                    }
                } // Fell Out of the world
                int end_mid;
                if (map_size % 2 == 0) end_mid = map_size / 2;
                else if (map_size % 2 == 1) end_mid = (map_size + 1) / 2;
                if (x == end_mid && y == 1) { the_end[x][y] = OBSIDIAN; } else the_end[x][y] = END_STONE;
                the_end[nxt_x][nxt_y] = END_PLAYER;
                x = nxt_x, y = nxt_y;
                hunger_step_summary++;
                statistics["distance_walked"] += 1;
            }
        } else if (todo == key_binding[4]) {
            int game_menu_return_val = game_menu();
            if (game_menu_return_val == 1) {
                end_return = 1;
                return;
            }
        } else if (todo == key_binding[5]) {
            player_attack_end();
        } else if (todo == key_binding[6]) {
            // use_item_end();
            eat_food();
        } else if (todo == key_binding[7]) {
            view_inventory();
        } else if (todo == key_binding[8] && allow_command == 1) {
            command();
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x05);
        } else if (todo == key_binding[8] && allow_command == 0) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
            printf(lang["game_overworld.no_permission"].c_str());
            Sleep(1000);
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x05);
        } else if (todo == key_binding[9]) {
            debug_screen = !debug_screen;
        } else if (todo == key_binding[10]) {
            view_advancements();
            system("color 0C");
        }
        clear_screen();
    }
}
