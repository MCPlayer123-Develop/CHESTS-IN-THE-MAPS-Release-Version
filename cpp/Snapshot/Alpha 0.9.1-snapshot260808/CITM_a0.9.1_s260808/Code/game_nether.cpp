#include "../Lib/game.h"
#include "../Lib/entity.h"
#include "../Lib/map.h"
#include "../Lib/ui.h"
#include "../Lib/save.h"
#include "../Lib/game_nether.h"
#include "../Lib/player.h"
#include "../Lib/game_end.h"

int nether[MAXN_SIZE][MAXN_SIZE], nether_portal_status = 0;
int lava_zombie_sum, burn_skeleton_sum, blaze_sum, burn_arrow_sum, fire_charge_sum;
MobData lava_zombie[MAXN_MOB], burn_skeleton[MAXN_MOB], blaze[MAXN_MOB];
MobData burn_arrow[MAXN_MOB], fire_charge[MAXN_MOB];

map<int, char> num_to_char_print_map_nether{
                {0, ' '},
                {1, 'N'},
                {2, skin_char},
                {3, 'D'},
                {4, 'C'},
                {5, 'Z'},
                {6, '4'},
                {7, '3'},
                {8, '2'},
                {9, '1'},
                {10, 'S'},
                {11, '4'},
                {12, '3'},
                {13, '2'},
                {14, '1'},
                {15, 'A'},
                {16, 'B'},
                {17, '4'},
                {18, '3'},
                {19, '2'},
                {20, '1'},
                {21, 'F'}
};
map<int, int> block_color_nether{
        {0, 0xC0},
        {1, 0x0C},
        {2, skin_color},
        {3, 0x50},
        {4, 0xE0},
        {5, 0x45},
        {6, 0x45},
        {7, 0x45},
        {8, 0x45},
        {9, 0x45},
        {10, 0x08},
        {11, 0x08},
        {12, 0x08},
        {13, 0x08},
        {14, 0x08},
        {15, 0x0F},
        {16, 0x64},
        {17, 0x64},
        {18, 0x64},
        {19, 0x64},
        {20, 0x64},
        {21, 0x60}
};
map<string, int> block_nether{
        {"chest:nether_stone", 0},
        {"chest:nether_brick", 1},
        {"chest:nether_player", 2},
        {"chest:nether_door_nether", 3},
        {"chest:nether_chest", 4},
        {"chest:lava_zombie_5", 5},
        {"chest:lava_zombie_4", 6},
        {"chest:lava_zombie_3", 7},
        {"chest:lava_zombie_2", 8},
        {"chest:lava_zombie_1", 9},
        {"chest:burn_skeleton_1", 10},
        {"chest:burn_skeleton_2", 11},
        {"chest:burn_skeleton_3", 12},
        {"chest:burn_skeleton_4", 13},
        {"chest:burn_skeleton_5", 14},
        {"chest:burn_arrow", 15},
        {"chest:blaze_5", 16},
        {"chest:blaze_4", 17},
        {"chest:blaze_3", 18},
        {"chest:blaze_2", 19},
        {"chest:blaze_1", 20},
        {"chest:fire_charge", 21}
};

int nether_block_check(int nether_x, int nether_y) {
    int nether_mid;
    if (map_size % 2 == 0) nether_mid = map_size / 2;
    else if (map_size % 2 == 1) nether_mid = (map_size + 1) / 2;
    if ((nether_x >= nether_mid - 1 && nether_x <= nether_mid + 1) || (
            nether_y >= nether_mid - 1 && nether_y <= nether_mid + 1)) {
        return NETHER_BRICK;
            } else {
                return NETHER_STONE;
            }
}
void game_nether(int regeneration) {
    system("cls");
    system("color 5F");
    printf("\n\n\n\n\n\n                                                  ");
    printf(lang["game_overworld.download_terrain"].c_str());
    Sleep(3000);
    system("cls");
    system("color 0C");
    if (regeneration == 1) generate_world_nether();
    while (1) {
        if (gamemode == 1) health = 20, hunger = 20;
        for (int i = 1; i <= lava_zombie_sum; i++) {
            if (lava_zombie[i].health == 5) nether[lava_zombie[i].x][lava_zombie[i].y] = LAVA_ZOMBIE_5;
            else if (lava_zombie[i].health == 4) nether[lava_zombie[i].x][lava_zombie[i].y] = LAVA_ZOMBIE_4;
            else if (lava_zombie[i].health == 3) nether[lava_zombie[i].x][lava_zombie[i].y] = LAVA_ZOMBIE_3;
            else if (lava_zombie[i].health == 2) nether[lava_zombie[i].x][lava_zombie[i].y] = LAVA_ZOMBIE_2;
            else if (lava_zombie[i].health == 1) nether[lava_zombie[i].x][lava_zombie[i].y] = LAVA_ZOMBIE_1;
        }
        for (int i = 1; i <= burn_skeleton_sum; i++) {
            if (burn_skeleton[i].health == 5) nether[burn_skeleton[i].x][burn_skeleton[i].y] = BURN_SKELETON_5;
            else if (burn_skeleton[i].health == 4) nether[burn_skeleton[i].x][burn_skeleton[i].y] = BURN_SKELETON_4;
            else if (burn_skeleton[i].health == 3) nether[burn_skeleton[i].x][burn_skeleton[i].y] = BURN_SKELETON_3;
            else if (burn_skeleton[i].health == 2) nether[burn_skeleton[i].x][burn_skeleton[i].y] = BURN_SKELETON_2;
            else if (burn_skeleton[i].health == 1) nether[burn_skeleton[i].x][burn_skeleton[i].y] = BURN_SKELETON_1;
        }
        for (int i = 1; i <= burn_arrow_sum; i++) {
            nether[burn_arrow[i].x][burn_arrow[i].y] = BURN_ARROW;
        }
        for (int i = 1; i <= blaze_sum; i++) {
            if (blaze[i].health == 5) nether[blaze[i].x][blaze[i].y] = BLAZE_5;
            else if (blaze[i].health == 4) nether[blaze[i].x][blaze[i].y] = BLAZE_4;
            else if (blaze[i].health == 3) nether[blaze[i].x][blaze[i].y] = BLAZE_3;
            else if (blaze[i].health == 2) nether[blaze[i].x][blaze[i].y] = BLAZE_2;
            else if (blaze[i].health == 1) nether[blaze[i].x][blaze[i].y] = BLAZE_1;
        }
        for (int i = 1; i <= fire_charge_sum; i++) {
            nether[fire_charge[i].x][fire_charge[i].y] = FIRE_CHARGE;
        }
        if (burn_time > 0) {
            //燃烧
            burn_time--, health--;
            statistics["damage_taken"] += 1;
            statistics["damage_dealt"] += 1;
            if (health <= 0) {
                death_message = "You were burn to death.";
            }
        }
        if (hunger_step_summary == 10) {
            //更新饱食度
            hunger--, hunger_step_summary = 0;
            nether_return = 1;
            write_game_data(0);
            nether_return = 0;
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
            if (death_val == 1) break;//Respawn
            else if (death_val == 2) {nether_return = 1; return ;}//Title Screen
            else if (death_val == 3) {nether_return = 1; return ;}//Hardcore Title Screen
        }
        if (x == 1 && y == 1) {
            system("color 5F");
            printf("\n\n\n\n\n\n                                                  ");
            printf(lang["game_overworld.download_terrain"].c_str());
            Sleep(3000);
            system("cls");
            system("color 03");
            x = 2, y = 2;
            return;
        }
        clear_screen();
        update_mobs_nether();
        print_map_nether();
        if (advancements[7] == 0) {
            advancements[7] = 1;
            printf(lang["game_overworld.advancement_prefix"].c_str());
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x05);
            printf(lang["view_advancements.adv7_name"].c_str());
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
            printf(lang["game_overworld.advancement_suffix"].c_str());
            Sleep(2000);
        }
        check_attack_nether();
        biome = 1;
        nether[x][y] = NETHER_PLAYER;
        char todo = getch();
        if (todo == key_binding[0] || todo == key_binding[1] || todo == key_binding[2] || todo == key_binding[3]) {
            int nxt_x = x, nxt_y = y;
            if (todo == key_binding[0]) nxt_y++, facing = 0;
            if (todo == key_binding[1]) nxt_x++, facing = 1;
            if (todo == key_binding[2]) nxt_y--, facing = 2;
            if (todo == key_binding[3]) nxt_x--, facing = 3;
            if (in(nxt_x, nxt_y) && (nether[nxt_x][nxt_y] == 0 || nether[nxt_x][nxt_y] == 1 || nether[nxt_x][nxt_y] == 3)) {
                nether[nxt_x][nxt_y] = 2;
                nether[x][y] = nether_block_check(x, y);
                x = nxt_x, y = nxt_y;
                hunger_step_summary++;
                statistics["distance_walked"] += 1;
            }
        } else if (todo == key_binding[4]) {
            int game_menu_return_val = game_menu();
            if (game_menu_return_val == 1) {
                nether_return = 1;
                return;
            }
        } else if (todo == key_binding[5]) {
            player_attack_nether();
        } else if (todo == key_binding[6]) {
            int goX, goY;
            goX = x, goY = y;
            if (facing == 0) goY++, facing = 0;
            if (facing == 1) goX++, facing = 1;
            if (facing == 2) goY--, facing = 2;
            if (facing == 3) goX--, facing = 3;
            if (in(goX, goY) && (abs(goX - x) < 2 && abs(goY - y) < 2) && nether[goX][goY] == 4) {
                chest_nether();
                nether[goX][goY] = nether_block_check(goX, goY);
            } else {
                use_item_nether();
                eat_food();
            }
        } else if (todo == key_binding[7]) {
            view_inventory();
        } else if (todo == key_binding[8] && allow_command == 1) {
            command();
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
        } else if (todo == key_binding[8] && allow_command == 0) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
            printf(lang["game_overworld.no_permission"].c_str());
            Sleep(1000);
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
        } else if (todo == key_binding[9]) {
            debug_screen = !debug_screen;
        } else if (todo == key_binding[10]) {
            view_advancements();
            system("color 0C");
        }
        clear_screen();
    }
}
