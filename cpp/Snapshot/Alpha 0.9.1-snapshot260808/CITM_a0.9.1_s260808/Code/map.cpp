#include "../Lib/game.h"
#include "../Lib/entity.h"
#include "../Lib/map.h"
#include "../Lib/ui.h"
#include "../Lib/save.h"
#include "../Lib/game_nether.h"
#include "../Lib/player.h"
#include "../Lib/game_end.h"

void print_map() {
    printf(lang["map.border_top"].c_str());
    printf(lang["map.money"].c_str());
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    printf("%9d", money);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
    printf(lang["map.health"].c_str());
    if (health > 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
    else if (health > 10 && health <= 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    else if (health <= 10) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf("%9d", health);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
    printf(lang["map.hunger"].c_str());
    if (hunger > 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
    else if (hunger > 10 && hunger <= 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    else if (hunger <= 10) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf("%7d", hunger);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
    printf(lang["map.border_bottom"].c_str());
    printf("\n");
    printf("  ");
    for (int i = 1; i <= map_size; i++) {
        printf("%3d", i);
    }
    printf("\n");
    for (int i = 1; i <= map_size; i++) {
        printf("%2d ", i);
        for (int j = 1; j <= map_size; j++) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), block_color[overworld[i][j]]);
            printf("[%c]", num_to_char_print_map[overworld[i][j]]);
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
        }
        printf("\n");
    }
    for (int i = 0; i < (int) message_list.size(); i++) {
        cout << message_list[i].message;
        message_list[i].tim--;
        if (message_list[i].tim == 0) message_list.erase(message_list.begin() + i);
    }
    if (debug_screen == 1) {
        printf("\n");
        printf("Map size:%d\n", map_size);
        printf("Position:(%d,%d)\n", x, y);
        printf("Facing:");
        if (facing == 0) printf("East");
        if (facing == 1) printf("South");
        if (facing == 2) printf("West");
        if (facing == 3) printf("North");
        printf("(facing:%d)\n", facing);
        printf("Biome:");
        cout << biome_name[biome] << endl;
        printf("hunger step summary for hunger:%d\n", hunger_step_summary);
        printf("Map dataization:\n");
        for (int i = 1; i <= map_size; i++) {
            for (int j = 1; j <= map_size; j++) {
                printf("%d ", overworld[i][j]);
            }
            printf("\n");
        }
        printf("Total item:\n");
        for (int i = 0; i < 21; i++) {
            printf("%d ", inventory[i]);
        }
        printf("\n");
        printf("Zombie Total:%d\n", zombie_sum);
        for (int i = 1; i <= zombie_sum; i++) {
            printf("Zombie Position:(%d,%d) health:%d\n", zombie[i].x, zombie[i].y, zombie[i].health);
        }
        printf("Skeleton Total:%d\n", skeleton_sum);
        for (int i = 1; i <= skeleton_sum; i++) {
            printf("Skeleton Position:(%d,%d) health:%d\n", skeleton[i].x, skeleton[i].y, skeleton[i].health);
        }
        printf("Arrow Total:%d\n", arrow_sum);
        for (int i = 1; i <= arrow_sum; i++) {
            if (arrow[i].x > 0 && arrow[i].y > 0)
                printf("Arrow Position:(%d,%d) facing:%d\n", arrow[i].x, arrow[i].y,
                       arrow[i].facing);
        }
    }
}

void print_map_nether() {
    printf(lang["map.border_top"].c_str());
    printf(lang["map.money"].c_str());
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    printf("%9d", money);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf(lang["map.health"].c_str());
    if (health > 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
    else if (health > 10 && health <= 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    else if (health <= 10) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf("%9d", health);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf(lang["map.hunger"].c_str());
    if (hunger > 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
    else if (hunger > 10 && hunger <= 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    else if (hunger <= 10) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf("%7d", hunger);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf(lang["map.border_bottom"].c_str());
    printf("\n");
    printf("  ");
    for (int i = 1; i <= map_size; i++) {
        printf("%3d", i);
    }
    printf("\n");
    for (int i = 1; i <= map_size; i++) {
        printf("%2d ", i);
        for (int j = 1; j <= map_size; j++) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), block_color_nether[nether[i][j]]);
            printf("[%c]", num_to_char_print_map_nether[nether[i][j]]);
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
        }
        printf("\n");
    }
    for (int i = 0; i < (int) message_list.size(); i++) {
        cout << message_list[i].message;
        message_list[i].tim--;
        if (message_list[i].tim == 0) message_list.erase(message_list.begin() + i);
    }
    if (debug_screen == 1) {
        printf("\n");
        printf("Map size:%d\n", map_size);
        printf("Position:(%d,%d)\n", x, y);
        printf("Facing:");
        if (facing == 0) printf("East");
        if (facing == 1) printf("South");
        if (facing == 2) printf("West");
        if (facing == 3) printf("North");
        printf("(facing:%d)\n", facing);
        printf("Biome:");
        cout << biome_name[biome] << endl;
        printf("hunger step summary for hunger:%d\n", hunger_step_summary);
        printf("Map dataization:\n");
        for (int i = 1; i <= map_size; i++) {
            for (int j = 1; j <= map_size; j++) {
                printf("%d ", nether[i][j]);
            }
            printf("\n");
        }
        printf("Lava Zombie Total:%d\n", lava_zombie_sum);
        for (int i = 1; i <= lava_zombie_sum; i++) {
            printf("Lava Zombie Position:(%d,%d) health:%d\n", lava_zombie[i].x, lava_zombie[i].y,
                   lava_zombie[i].health);
        }
        printf("Burn Skeleton Total:%d\n", burn_skeleton_sum);
        for (int i = 1; i <= burn_skeleton_sum; i++) {
            printf("Burn Skeleton Position:(%d,%d) health:%d\n", burn_skeleton[i].x, burn_skeleton[i].y,
                   burn_skeleton[i].health);
        }
        printf("Burn Arrow Total:%d\n", burn_arrow_sum);
        for (int i = 1; i <= burn_arrow_sum; i++) {
            if (burn_arrow[i].x > 0 && burn_arrow[i].y > 0)
                printf("Burn Arrow Position:(%d,%d) facing:%d\n",
                       burn_arrow[i].x, burn_arrow[i].y,
                       burn_arrow[i].facing);
        }
        printf("Total item:\n");
        for (int i = 0; i < 21; i++) {
            printf("%d ", inventory[i]);
        }
    }
}

void print_map_end() {
    printf(lang["map.border_top"].c_str());
    printf(lang["map.money"].c_str());
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    printf("%9d", money);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x05);
    printf(lang["map.health"].c_str());
    if (health > 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
    else if (health > 10 && health <= 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    else if (health <= 10) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf("%9d", health);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x05);
    printf(lang["map.hunger"].c_str());
    if (hunger > 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
    else if (hunger > 10 && hunger <= 15) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0E);
    else if (hunger <= 10) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
    printf("%7d", hunger);
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x05);
    printf(lang["map.border_bottom"].c_str());
    printf("\n");
    printf("  ");
    for (int i = 1; i <= map_size; i++) {
        printf("%3d", i);
    }
    printf("\n");
    for (int i = 1; i <= map_size; i++) {
        printf("%2d ", i);
        for (int j = 1; j <= map_size; j++) {
            int end_block_color = block_color_end[the_end[i][j]];
            for (int p = 1; p <= enderman_sum; p++) {
                if (enderman[p].x == i && enderman[p].y == j && enderman[p].hostile) { end_block_color = 0xf5; }
            }
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), end_block_color);
            printf("[%c]", num_to_char_print_map_end[the_end[i][j]]);
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x05);
        }
        printf("\n");
    }
    for (int i = 0; i < (int) message_list.size(); i++) {
        cout << message_list[i].message;
        message_list[i].tim--;
        if (message_list[i].tim == 0) message_list.erase(message_list.begin() + i);
    }
    if (debug_screen == 1) {
        printf("\n");
        printf("Map size:%d\n", map_size);
        printf("Position:(%d,%d)\n", x, y);
        printf("Facing:");
        if (facing == 0) printf("East");
        if (facing == 1) printf("South");
        if (facing == 2) printf("West");
        if (facing == 3) printf("North");
        printf("(facing:%d)\n", facing);
        printf("Biome:");
        cout << biome_name[biome] << endl;
        printf("hunger step summary for hunger:%d\n", hunger_step_summary);
        printf("Map dataization:\n");
        for (int i = 1; i <= map_size; i++) {
            for (int j = 1; j <= map_size; j++) {
                printf("%d ", the_end[i][j]);
            }
            printf("\n");
        }
        printf("Enderman Total:%d\n", enderman_sum);
        for (int i = 1; i <= enderman_sum; i++) {
            printf("Enderman Position:(%d,%d) health:%d\n", enderman[i].x, enderman[i].y,
                   enderman[i].health);
        }
        printf("Total item:\n");
        for (int i = 0; i < 21; i++) {
            printf("%d ", inventory[i]);
        }
    }
}

void generate_wall(int start_x, int start_y) {
    const int dirxs[] = {-2, 2, 0, 0};
    const int dirys[] = {0, 0, -2, 2};

    stack<std::pair<int, int> > stack;
    overworld[start_x][start_y] = DIRT;
    stack.push({start_x, start_y});

    while (!stack.empty()) {
        auto [r, c] = stack.top();

        vector<int> validDirs;
        for (int d = 0; d < 4; ++d) {
            int nxt_x = r + dirxs[d], nxt_y = c + dirys[d];
            if (in(nxt_x, nxt_y) && overworld[nxt_x][nxt_y] == WALL) {
                validDirs.push_back(d);
            }
        }

        if (!validDirs.empty()) {
            int chosen = validDirs[rnd(0, validDirs.size() - 1)];
            int nr = r + dirxs[chosen], nc = c + dirys[chosen];

            overworld[r + dirxs[chosen] / 2][c + dirys[chosen] / 2] = 0;
            overworld[nr][nc] = 0;
            stack.push({nr, nc});
        } else {
            stack.pop();
        }
    }
}
void generate_wall_openness() {
    for (int i = 1; i <= map_size; i++) {
        for (int j = 1; j <= map_size; j++) {
            if (overworld[i][j] != WALL) continue;
            int openness_rnd = rnd(1, 100);
            if (openness_rnd <= openness) {overworld[i][j] = DIRT;}
        }
    }
}
void generate_way_to_end(int end_x, int end_y) {
    if (overworld[end_x][end_y] == 0) return;
    int r = end_x, c = end_y;
    while (overworld[r][c] == WALL) {
        overworld[r][c] = DIRT;
        if (r > 2) --r;
        else if (c > 2) --c;
        else break;
    }
}

void generate_world() {
    for (int i = 1; i <= map_size; i++) {
        for (int j = 1; j <= map_size; j++) {
            overworld[i][j] = WALL, visited[i][j] = false;
        }
    }

    generate_wall(2, 2);
    generate_wall_openness();
    generate_way_to_end(map_size - 1, map_size - 1);

    for (int i = 1; i <= rnd(0, map_size - 1); i++) {
        int chest_x = rnd(1, map_size), chest_y = rnd(1, map_size);
        while ((chest_x == 2 && chest_y == 2) || (chest_x == map_size - 1 && chest_y == map_size - 1)) {
            chest_x = rnd(1, map_size), chest_y = rnd(1, map_size);
        }
        overworld[chest_x][chest_y] = CHEST;
    }

    zombie_sum = map_size / 3;
    skeleton_sum = 2;
    for (int i = 1; i <= rnd(0, map_size - 1); i++) {
        int chest_x = rnd(0, map_size), chest_y = rnd(0, map_size);
        if (chest_x == 0) chest_x++;
        if (chest_y == 0) chest_y++;
        overworld[chest_x][chest_y] = CHEST;
    }
    for (int i = 1; i <= zombie_sum; i++) {
        //生成僵尸
        zombie[i].x = rnd(0, map_size), zombie[i].y = rnd(0, map_size);
        if (zombie[i].x == 0) zombie[i].x++;
        if (zombie[i].y == 0) zombie[i].y++;
        if (zombie[i].x == map_size - 1) zombie[i].x--;
        if (zombie[i].y == map_size - 1) zombie[i].y--;
        overworld[zombie[i].x][zombie[i].y] = 9;
        zombie[i].health = 3;
        zombie[i].hostile = true;
    }
    for (int i = 1; i <= skeleton_sum; i++) {
        //生成骷髅
        skeleton[i].x = rnd(0, map_size), skeleton[i].y = rnd(0, map_size);
        if (skeleton[i].x == 0) skeleton[i].x++;
        if (skeleton[i].y == 0) skeleton[i].y++;
        if (skeleton[i].x == map_size - 1) skeleton[i].x--;
        if (skeleton[i].y == map_size - 1) skeleton[i].y--;
        overworld[skeleton[i].x][skeleton[i].y] = 14;
        skeleton[i].health = 3;
        skeleton[i].hostile = true;
    }
    for (int i = 1; i <= arrow_sum; i++) {
        arrow[i].x = 0, arrow[i].y = 0;
    }
    x = 2, y = 2;
    overworld[x][y] = PLAYER;
    overworld[map_size - 1][map_size - 1] = DOOR;
}

void generate_world_nether() {
    int nether_mid;
    if (map_size % 2 == 0) nether_mid = map_size / 2;
    else if (map_size % 2 == 1) nether_mid = (map_size + 1) / 2;
    for (int i = 1; i <= map_size; i++) {
        for (int j = 1; j <= map_size; j++) {
            if (i == nether_mid - 1 || i == nether_mid || i == nether_mid + 1 || j == nether_mid - 1 || j == nether_mid
                || j == nether_mid + 1) {
                nether[i][j] = 1;
            } else {
                nether[i][j] = 0;
            }
        }
    }
    nether[1][1] = 3;
    x = 1, y = 2;
    nether[x][y] = 2;
    nether[nether_mid][nether_mid] = 4;
    if (map_size < 10) lava_zombie_sum = 1;
    else lava_zombie_sum = 2;
    for (int i = 1; i <= lava_zombie_sum; i++) {
        lava_zombie[i].x = rnd(nether_mid - 1, nether_mid + 1);
        lava_zombie[i].y = rnd(nether_mid - 1, nether_mid + 1);
        if (lava_zombie[i].x == nether_mid && lava_zombie[i].y == nether_mid) {
            lava_zombie[i].x++;
        }
        lava_zombie[i].health = 5;
        nether[lava_zombie[i].x][lava_zombie[i].y] = LAVA_ZOMBIE_5;
        lava_zombie[i].hostile = true;
    }
    if (map_size < 10) burn_skeleton_sum = 1;
    else burn_skeleton_sum = 2;
    for (int i = 1; i <= burn_skeleton_sum; i++) {
        burn_skeleton[i].x = rnd(nether_mid - 1, nether_mid + 1);
        burn_skeleton[i].y = rnd(1, nether_mid - 2);
        burn_skeleton[i].health = 5;
        nether[burn_skeleton[i].x][burn_skeleton[i].y] = BURN_SKELETON_5;
        burn_skeleton[i].hostile = true;
    }
    if (map_size < 10) blaze_sum = 1;
    else blaze_sum = 2;
    for (int i = 1; i <= blaze_sum; i++) {
        blaze[i].x = rnd(nether_mid - 1, nether_mid + 1);
        blaze[i].y = rnd(nether_mid + 2, 2 * nether_mid - 1);
        blaze[i].health = 5;
        nether[blaze[i].x][blaze[i].y] = BLAZE_5;
        blaze[i].hostile = true;
    }
}

void generate_world_end() {
    for (int i = 1; i <= map_size; i++) {
        for (int j = 1; j <= map_size; j++) {
            if (i == 1 || i == map_size || j == 1 || j == map_size) the_end[i][j] = END_VOID;
            else the_end[i][j] = END_STONE;
        }
    }
    int end_mid;
    if (map_size % 2 == 0) end_mid = map_size / 2;
    else if (map_size % 2 == 1) end_mid = (map_size + 1) / 2;
    x = end_mid, y = 1;
    the_end[x][y] = END_PLAYER;
    enderman_sum = (map_size / 4) * (map_size / 4);
    for (int i = 1; i <= enderman_sum; i++) {
        enderman[i].x = rnd(2, map_size - 1);
        enderman[i].y = rnd(2, map_size - 1);
        enderman[i].health = 5;
        the_end[enderman[i].x][enderman[i].y] = ENDERMAN_5;
        enderman[i].hostile = false;
    }
    enderman[1].hostile = true; // Debug Used
}
