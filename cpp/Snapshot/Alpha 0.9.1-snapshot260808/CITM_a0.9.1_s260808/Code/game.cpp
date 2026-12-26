#include "../Lib/game.h"
#include "../Lib/entity.h"
#include "../Lib/map.h"
#include "../Lib/ui.h"
#include "../Lib/save.h"
#include "../Lib/game_nether.h"
#include "../Lib/player.h"
#include "../Lib/game_end.h"
using namespace std;
int map_size, inventory[500], x, y, facing, money = 0, health = 20, hunger = 20, hunger_step_summary = 0, biome;
int overworld[MAXN_SIZE][MAXN_SIZE];
int direction_x[4] = {0, 1, 0, -1};
int direction_y[4] = {1, 0, -1, 0};
int allow_command, is_regeneration_world, keepInventory, burn_time = 0, gamemode, fell_void = false, openness;
int visited[MAXN_SIZE][MAXN_SIZE], advancements[105], is_found_way = 0, debug_screen = 0, nether_return = 0, end_return = 0;
int item_prize[30] = {
    1, 5, 100, 100, 200, 300, 1000, 5000, 100000, 500000, 300000, 0, 0, 10, 0, 100000, 200000, 0, 0, 0, 0
};
string world_name = "";
char key_binding[30] = {
    'd', 's', 'a', 'w', 13, 'j', 'k', 'e', '/', '1', 'l'
};

int zombie_sum, skeleton_sum, arrow_sum;
MobData zombie[MAXN_MOB], skeleton[MAXN_MOB];
MobData arrow[MAXN_MOB];

vector<mssg> message_list;

vector<string> getAllDatSave() {
    vector<string> list;
    WIN32_FIND_DATA ffd;
    HANDLE hFind = FindFirstFile("../Saves/*.dat", &ffd);
    if (hFind == INVALID_HANDLE_VALUE) {
        hFind = FindFirstFile("Saves/*.dat", &ffd);
    }
    do {
        if (strcmp(ffd.cFileName, ".") == 0 || strcmp(ffd.cFileName, "..") == 0) continue;
        string name = ffd.cFileName;
        size_t pos = name.rfind(".dat");
        if (pos != string::npos && pos == name.size() - 4) {
            list.push_back(name);
        }
    } while (FindNextFile(hFind, &ffd));
    FindClose(hFind);
    return list;
}

string death_message = "";
string title_slogan[30] = {
    "The Next Level!It's the Nether!",
    "Will you open chests again?",
    "Open Chests,kill Mobs!",
    "Made By MCPlayer123!",
    "Canary Made By ZycNotFound!",
    "Publicize By kaikaikaihuaya!",
    "Inspiration By Heletong!",
    "Noooooooooooo!I want to play CHESTS IN THE MAPS!",
    "Where is the door???",
    "There's a chest!",
    "The colorful world!"
};
string biome_name[10] = {
    "chest:Overworld",
    "chest:Nether",
    "chest:The End"
};
int skin_color;
char skin_char;

map<int, char> num_to_char_print_map{
    {0, ' '},
    {1, ' '},
    {2, ' '},
    {3, ' '},
    {4, ' '},
    {5, 'W'},
    {6, 'W'},
    {7, 'W'},
    {8, 'C'},
    {9, 'Z'},
    {10, skin_char},
    {11, 'D'},
    {12, '2'},
    {13, '1'},
    {14, 'S'},
    {15, '2'},
    {16, '1'},
    {17, 'A'},
    {18, 'D'},
    {19, 'D'}
};
map<int, int> block_color = {
    {0, 0xF0},
    {1, 0xF0},
    {2, 0xF0},
    {3, 0xF0},
    {4, 0xF0},
    {5, 0xCF},
    {6, 0xCF},
    {7, 0xCF},
    {8, 0xE0},
    {9, 0xAF},
    {10, skin_color},
    {11, 0x80},
    {12, 0xAF},
    {13, 0xAF},
    {14, 0xF0},
    {15, 0xF0},
    {16, 0xF0},
    {17, 0xF0},
    {18, 0x50},
    {19, 0x0A}
};
map<string, int> item{
    {"chest:cobblestone", 0},
    {"chest:coal", 1},
    {"chest:iron_ingot", 2},
    {"chest:gold_ingot", 3},
    {"chest:redstone", 4},
    {"chest:lapis_lazuli", 5},
    {"chest:emerald", 6},
    {"chest:diamond", 7},
    {"chest:ender_pearl", 8},
    {"chest:potion_of_healing", 9},
    {"chest:splash_potion_of_harming", 10},
    {"chest:rotten_flesh", 11},
    {"chest:bone", 12},
    {"chest:bread", 13},
    {"chest:flint_and_steel", 14},
    {"chest:nether_quartz", 15},
    {"chest:glowstone", 16},
    {"chest:tape_happy_chests", 17},
    {"chest:tape_stressful", 18},
    {"chest:tape_lava_zombie", 19},
    {"chest:end_key", 20}
};
map<string, int> block_overworld{
    {"chest:dirt", 0},
    {"chest:wall", 5},
    {"chest:chest", 8},
    {"chest:zombie_3", 9},
    {"chest:player", 10},
    {"chest:door", 11},
    {"chest:zombie_2", 12},
    {"chest:zombie_1", 13},
    {"chest:skeleton_3", 14},
    {"chest:skeleton_2", 15},
    {"chest:skeleton_1", 16},
    {"chest:arrow", 17},
    {"chest:nether_door_overworld", 18}
};
map<string, int> statistics{
    {"chests_opend", 0},
    {"damage_taken", 0},
    {"damage_dealt", 0},
    {"distance_walked", 0},
    {"food_ate", 0},
    {"game_quit", 0},
    {"mob_kills", 0},
    {"tape_played", 0},
    {"ender_pearl_used", 0},
    {"potion_used", 0},
    {"command_used", 0}
};
map<int, string> statistics_name{
    {1, "chests_opend"},
    {2, "damage_taken"},
    {3, "damage_dealt"},
    {4, "distance_walked"},
    {5, "food_ate"},
    {6, "game_quit"},
    {7, "mob_kills"},
    {8, "tape_played"},
    {9, "ender_pearl_used"},
    {10, "potion_used"},
    {11, "command_used"}
};
map<string, string> lang = {};
int language = 1;
string language_name[1005] = {
    "English (US)",
    "简体中文（中国大陆）",
    "繁體中文（香港特別行政區）",
    "Français (France)",
    "Русский (Россия)",
    "العربية",
    "Español (España)",
    "portugués (Portugal)",
    "日本語 (日本語)",
    "Deutsch (Deutschland)",
    "So Far Away Language (Far Away)",
    "LOLCAT (Kingdom of Cats)",
    "文言 (華夏)",
    "Русский (СССР)",
    "English (UK)"
};
string language_file_name[1005] = {
    "en_US.txt", "zh_CN.txt", "zh_HK.txt", "fr.txt", "ru.txt", "ar.txt", "sp.txt", "pr.txt", "ja.txt", "de_DE.txt",
    "So_Far_Away.txt", "lol_us.txt", "lzh.txt", "ru_cccp.txt", "en_GB.txt"
};

int rnd(int l, int r) {
    thread_local mt19937 engine(random_device{}());
    uniform_int_distribution<int> dist(l, r);
    return dist(engine);
}

bool in(int x, int y) {
    return x >= 1 && x <= map_size && y >= 1 && y <= map_size;
}
void cursor_set_pos(int x, int y) {
    COORD pos = {static_cast<SHORT>(x), static_cast<SHORT>(y)};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
void get_cursor_pos(int &x, int &y) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        x = csbi.dwCursorPosition.X;
        y = csbi.dwCursorPosition.Y;
    }
}

void clear_screen() {
    system("cls");
    int cursor_pos_x = 0, cursor_pos_y = 0;
    get_cursor_pos(cursor_pos_x, cursor_pos_y);
    for (int i = 0; i <= cursor_pos_y * 100; i++) {
        printf("\b");
    }
}

char get_key() {
    while (!_kbhit()) Sleep(1);
    return _getch();
}

string get_version(string get_version_world_name) {
    string read_path = "../Saves/" + get_version_world_name;
    FILE *fp = fopen(read_path.c_str(), "r");
    if (fp == NULL) read_path = "Saves/" + get_version_world_name, fp = fopen(read_path.c_str(), "r");
    string version = "";
    char buf[1005];
    fscanf(fp, "%s", buf);
    version = buf;
    fclose(fp);
    return version;
}

void init_game_data() {
    map_size = 0, inventory[500] = 0, x = 0, y = 0, facing = 0, money = 0, health = 20, hunger = 20, hunger_step_summary = 0, biome = 0;
    allow_command = 0, is_regeneration_world = 0, keepInventory = 0, burn_time = 0, gamemode = 0, fell_void = false;
    is_found_way = 0, debug_screen = 0, nether_return = 0, end_return = 0;
    memset(overworld, 0, sizeof(overworld));
    memset(nether, 0, sizeof(nether));
    memset(visited, 0, sizeof(visited));
    memset(advancements, 0, sizeof(advancements));
    memset(inventory, 0, sizeof(inventory));
    while (!message_list.empty()) { message_list.erase(message_list.begin()); }
}

void game_overworld() {
    system("color 03");
    system("cls");
    printf(lang["game_overworld.save"].c_str());
    printf(lang["game_overworld.regenerate"].c_str());
    cin >> is_regeneration_world;
    if (is_regeneration_world == 1) {
        init_game_data();
        printf(lang["game_overworld.options"].c_str());
        printf(lang["game_overworld.world_name"].c_str());
        cin >> world_name;
        world_name += ".dat";
        printf(lang["game_overworld.map_size"].c_str());
        cin >> map_size;
        map_size = max(5, map_size), map_size = min(20, map_size);
        printf(lang["game_overworld.gamemode"].c_str());
        cin >> gamemode;
        if (gamemode < 0 || gamemode > 2) gamemode = 0;
        printf(lang["game_overworld.allow_command"].c_str());
        cin >> allow_command;
        printf(lang["game_overworld.game_rules"].c_str());
        printf(lang["game_overworld.keep_inventory"].c_str());
        scanf("%d", &keepInventory);
        printf(lang["game_overworld.map_openness"].c_str());
        scanf("%d", &openness);
        skin_char = 'Y', skin_color = 0x9F;
        num_to_char_print_map[PLAYER] = skin_char;
        num_to_char_print_map_nether[NETHER_PLAYER] = skin_char;
        num_to_char_print_map_end[END_PLAYER] = skin_char;
        block_color[PLAYER] = skin_color;
        block_color_nether[NETHER_PLAYER] = skin_color;
        block_color_end[END_PLAYER] = skin_color;
        generate_world();
    } else if (is_regeneration_world == 0) {
        system("cls");
        int select_world = 0;
        while (1) {
            vector<string> saves = getAllDatSave();
            printf(lang["game_overworld.select_world"].c_str());
            for (int i = 0; i < saves.size(); i++) {
                if (select_world == i) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0xF0); }
                cout << saves[i] << " Version:" << get_version(saves[i]) << endl;
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
            }
            char todo = getch();
            if (todo == 'w') select_world = max(0, select_world - 1);
            else if (todo == 's') select_world = min((int) saves.size() - 1, select_world + 1);
            else if (todo == 13) {
                if (get_version(saves[select_world]) != "Alpha_0.9.1_snapshot260808") {
                    printf(lang["game_overworld.version_wrong"].c_str(), get_version(saves[select_world]).c_str());
                    printf(lang["game_overworld.version_wrong_0"].c_str());
                    printf(lang["game_overworld.version_wrong_1"].c_str());
                    char version_wrong_select = getch();
                    if (version_wrong_select == '0') { continue; } else if (version_wrong_select == '1') {
                        printf(lang["game_overworld.version_wrong_confirm"].c_str());
                        system("pause");
                    }
                }
                world_name = saves[select_world];
                break;
            } else if (todo == 'q') return;
            else if (todo == 'd') {
                printf(lang["game_overworld.world_delete_confirm"].c_str(), saves[select_world].c_str());
                char delect_select = getch();
                if (delect_select == '0') {
                    system("cls");
                    continue;
                } else if (delect_select == '1') {
                    string del_path = "../Saves/" + saves[select_world];
                    FILE *fp = fopen(del_path.c_str(), "r");
                    if (fp == NULL) del_path = "Saves/" + saves[select_world], fp = fopen(del_path.c_str(), "r");
                    if (fp != NULL) {
                        if (fclose(fp) != 0) perror("Close File Failed.");
                        string sub_cmd = "del /f /q \"" + del_path + "\"";
                        system(sub_cmd.c_str());
                    }
                    del_path = "../Saves/skin_" + saves[select_world] + ".txt";
                    fp = fopen(del_path.c_str(), "r");
                    if (fp == NULL) del_path = "Saves/" + saves[select_world], fp = fopen(del_path.c_str(), "r");
                    if (fp != NULL) {
                        if (fclose(fp) != 0) perror("Close File Failed.");
                        string sub_cmd = "del /f /q \"" + del_path + "\"";
                        system(sub_cmd.c_str());
                    }
                }
            }
            system("cls");
        }
        read_game_data();
        num_to_char_print_map[PLAYER] = skin_char;
        num_to_char_print_map_nether[NETHER_PLAYER] = skin_char;
        num_to_char_print_map_end[END_PLAYER] = skin_char;
        block_color[PLAYER] = skin_color;
        block_color_nether[NETHER_PLAYER] = skin_color;
        block_color_end[END_PLAYER] = skin_color;
    }

    system("cls");
    if (is_regeneration_world == 0 && nether_return == 1) {
        nether_return = 0;
        game_nether(0);
        if (nether_return == 1) {
            write_game_data(0);
            return;
        }
        system("color 03");
        generate_world();
    } else if (is_regeneration_world == 0 && end_return == 1) {
        end_return = 0;
        game_end(0);
        if (end_return == 1) {
            write_game_data(0);
            return;
        }
        system("color 03");
        generate_world();
    }
    while (1) {
        health = 20;
        hunger = 20;
        is_found_way = 0;
        //构建地图
        while (1) {
            if (gamemode == 1) health = 20, hunger = 20;
            for (int i = 1; i <= zombie_sum; i++) {
                //及时渲染怪物
                if (zombie[i].health == 3) overworld[zombie[i].x][zombie[i].y] = ZOMBIE_3;
                else if (zombie[i].health == 2) overworld[zombie[i].x][zombie[i].y] = ZOMBIE_2;
                else if (zombie[i].health == 1) overworld[zombie[i].x][zombie[i].y] = ZOMBIE_1;
            }
            for (int i = 1; i <= skeleton_sum; i++) {
                if (skeleton[i].health == 3) overworld[skeleton[i].x][skeleton[i].y] = SKELETON_3;
                else if (skeleton[i].health == 2) overworld[skeleton[i].x][skeleton[i].y] = SKELETON_2;
                else if (skeleton[i].health == 1) overworld[skeleton[i].x][skeleton[i].y] = SKELETON_1;
            }
            for (int i = 1; i <= arrow_sum; i++) {
                overworld[arrow[i].x][arrow[i].y] = ARROW;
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
                write_game_data(0);
            }
            if (hunger == 20) {
                health++;
                health = min(health, 20);
            }
            if (hunger == 0) {
                health--;
                if (health <= 0) {
                    death_message = "You starved to death.";
                }
            }
            if (health <= 0) {
                int death_val = player_died();
                if (death_val == 1) break; //Respawn
                else if (death_val == 2) { return; } //Title Screen
                else if (death_val == 3) { return; } //Hardcore Title Screen
            }
            if (x == map_size - 1 && y == map_size - 1 && nether_portal_status == 1) {
                overworld[x][y] = 0;
                arrow_sum = 0;
                for (int i = 1; i <= arrow_sum; i++) {
                    arrow[i].x = 0, arrow[i].y = 0;
                }
                nether_portal_status = 0;
                game_nether(1);
                if (nether_return == 1) {
                    statistics["game_quit"] += 1;
                    write_game_data(0);
                    return;
                }
                system("cls");
                system("color 03");
                break;
            }
            if (x == map_size - 1 && y == map_size - 1 && end_portal_status == 1) {
                overworld[x][y] = 0;
                arrow_sum = 0;
                for (int i = 1; i <= arrow_sum; i++) {
                    arrow[i].x = 0, arrow[i].y = 0;
                }
                end_portal_status = 0;
                game_end(1);
                if (end_return == 1) {
                    statistics["game_quit"] += 1;
                    write_game_data(0);
                    return;
                }
                system("cls");
                system("color 03");
                break;
            }
            if (x == map_size - 1 && y == map_size - 1) {
                if (advancements[4] == 0) {
                    advancements[4] = 1;
                    printf(lang["game_overworld.advancement_prefix"].c_str());
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
                    printf(lang["view_advancements.adv4_name"].c_str());
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
                    printf(lang["game_overworld.advancement_suffix"].c_str());
                    Sleep(2000);
                    system("cls");
                }
                printf("\n\n\n\n\n\n");
                printf(lang["game_overworld.end_message"].c_str());
                printf("\n\n\n");
                int end_select;
                printf(lang["game_overworld.end_options"].c_str());
                cin >> end_select;
                arrow_sum = 0;
                memset(arrow, 0, sizeof(arrow));
                memset(arrow, 0, sizeof(arrow));
                nether_portal_status = 0;
                if (end_select == 0) {
                    return;
                }
                if (end_select == 1) {
                    x = 2, y = 2;
                    break;
                }
                if (end_select == 2) {
                    shop();
                    x = 2, y = 2;
                    break;
                }
            }
            overworld[x][y] = PLAYER;
            biome = 0;
            clear_screen();
            update_mobs_overworld();
            print_map();
            check_attack_overworld();
            char todo;
            todo = getch();
            int nxt_x = x, nxt_y = y;
            if (todo == key_binding[0] || todo == key_binding[1] || todo == key_binding[2] || todo == key_binding[3]) {
                if (todo == key_binding[0]) nxt_y++, facing = 0;
                if (todo == key_binding[1]) nxt_x++, facing = 1;
                if (todo == key_binding[2]) nxt_y--, facing = 2;
                if (todo == key_binding[3]) nxt_x--, facing = 3;
                if (in(nxt_x, nxt_y) && (overworld[nxt_x][nxt_y] < WALL || overworld[nxt_x][nxt_y] == DOOR || overworld[
                                             nxt_x][nxt_y] == ARROW
                                         || overworld[nxt_x][nxt_y] == NETHER_PORTAL_OVERWORLD || overworld[nxt_x][
                                             nxt_y] == END_PORTAL_OVERWORLD)) {
                    overworld[nxt_x][nxt_y] = PLAYER;
                    overworld[x][y] = DIRT;
                    x = nxt_x, y = nxt_y;
                    hunger_step_summary++;
                    statistics["distance_walked"] += 1;
                }
            } else if (todo == key_binding[4]) {
                int game_menu_return_val = game_menu();
                if (game_menu_return_val == 1) {
                    statistics["game_quit"] += 1;
                    write_game_data(0);
                    return;
                }
            } else if (todo == key_binding[5]) {
                player_attack_overworld();
            } else if (todo == key_binding[6]) {
                nxt_x = x, nxt_y = y;
                if (facing == 0) nxt_y++, facing = 0;
                if (facing == 1) nxt_x++, facing = 1;
                if (facing == 2) nxt_y--, facing = 2;
                if (facing == 3) nxt_x--, facing = 3;
                if (in(nxt_x, nxt_y) && (abs(nxt_x - x) < 2 && abs(nxt_y - y) < 2) && overworld[nxt_x][nxt_y] == 8) {
                    chest();
                    overworld[nxt_x][nxt_y] = 0;
                    if (advancements[3] == 0) {
                        advancements[3] = 1;
                        printf(lang["game_overworld.advancement_prefix"].c_str());
                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0A);
                        printf(lang["view_advancements.adv3_name"].c_str());
                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
                        printf(lang["game_overworld.advancement_suffix"].c_str());
                        Sleep(2000);
                    }
                } else {
                    use_item();
                    eat_food();
                }
            } else if (todo == key_binding[7]) {
                view_inventory();
            } else if (todo == key_binding[8] && allow_command == 1) {
                command();
            } else if (todo == key_binding[8] && allow_command == 0) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x0C);
                printf(lang["game_overworld.no_permission"].c_str());
                Sleep(1000);
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 0x03);
            } else if (todo == key_binding[9]) {
                debug_screen = !debug_screen;
            } else if (todo == key_binding[10]) {
                view_advancements();
            }
        }
        generate_world();
    }
}