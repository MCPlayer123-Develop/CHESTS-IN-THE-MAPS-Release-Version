#ifndef GAME_H
#define GAME_H
#include<iostream>
#include<windows.h>
#include<conio.h>
#include<algorithm>
#include<fstream>
#include<map>
#include<ctime>
#include<cstring>
#include<cmath>
#include<vector>
#include<cstdlib>
#include<queue>
#include<unordered_map>
#include<random>
#include<stack>
using namespace std;
const int MAXN_SIZE = 55, MAXN_MOB = 20 * 20 + 100;
extern int map_size, inventory[500], x, y, facing, money, health, hunger, hunger_step_summary, biome;
extern int overworld[MAXN_SIZE][MAXN_SIZE];
extern int direction_x[4];
extern int direction_y[4];
extern int allow_command, is_regeneration_world, keepInventory, burn_time, gamemode, fell_void, openness;
extern int visited[MAXN_SIZE][MAXN_SIZE], advancements[105], is_found_way, debug_screen, nether_return, end_return;
extern int item_prize[30];
extern string world_name;
extern string l[10005];
extern char key_binding[30];

struct MobData {
	int x, y, health, facing;
	bool hostile;
};
extern int zombie_sum, skeleton_sum, lava_zombie_sum, burn_skeleton_sum, arrow_sum, burn_arrow_sum, blaze_sum, fire_charge_sum;
extern MobData zombie[MAXN_MOB], skeleton[MAXN_MOB];
extern MobData arrow[MAXN_MOB];
struct mssg {
	string message;
	int tim;
	int color[100005];
};
extern vector < mssg > message_list;

extern string death_message;
extern string title_slogan[30];
extern string biome_name[10];
extern int skin_color;
extern char skin_char;
extern map<string, string> lang;
extern int language;
extern string language_name[1005];
extern string language_file_name[1005];

extern map<int, char> num_to_char_print_map;
extern map<int, int> block_color;
extern map<string, int> item, block_overworld;
extern map<string, int> statistics;
extern map<int, string> statistics_name;

extern vector<string> getAllDatSave();

enum blocks_overworld {
	DIRT = 0,
	WALL = 5,
	CHEST = 8,
	ZOMBIE_3 = 9,
	PLAYER = 10,
	DOOR = 11,
	ZOMBIE_2 = 12,
	ZOMBIE_1 = 13,
	SKELETON_3 = 14,
	SKELETON_2 = 15,
	SKELETON_1 = 16,
	ARROW = 17,
	NETHER_PORTAL_OVERWORLD = 18,
	END_PORTAL_OVERWORLD = 19
};

int rnd(int l, int r);
bool in(int x, int y);
char get_key();
void cursor_set_pos(int x, int y);
void get_cursor_pos(int &x, int &y);
void clear_screen();
string get_version(string get_version_world_name);
void init_game_data();

void game_overworld();
void game_nether(int regeneration);

void read_game_data();
void write_game_data();
void read_game_settings();
void save_game_settings();

void eggs_mcplayer123();

#endif
