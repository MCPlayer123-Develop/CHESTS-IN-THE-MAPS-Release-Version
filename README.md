# CHESTS IN THE MAPS

## 项目简介
《CHESTS IN THE MAPS》是一款风格类似 Minecraft 的 C++ 控制台冒险游戏。
玩家将在随机生成的地图中探索、开箱子、收集资源、击败怪物，并前往下界与末地继续挑战。

## 核心玩法
- 随机生成主世界、下界和末地地图，地图包含墙壁、空地、箱子、怪物和传送门。
- 控制玩家移动、攻击怪物、打开箱子、使用物品、购买或出售道具。
- 收集圆石、煤炭、铁、金、红石、青金石、绿宝石和钻石等资源。
- 使用末影珍珠、治疗药水、伤害药水、打火石、录音带和末地钥匙等道具。
- 与僵尸、骷髅、熔岩僵尸、烈焰人、燃烧骷髅和末影人战斗。
- 解锁成就，探索商店、下界传送门、末地传送门和本地存档系统。

## 游戏系统
- 玩家系统：生命值、饱食度、金钱、背包和物品栏。
- 地图系统：随机地图生成、路线生成、方块渲染和三维维度切换。
- 怪物系统：近战与远程怪物、追踪、攻击和掉落机制。
- 商店系统：购买或出售物品，并使用金钱交换稀有道具。
- 指令系统：支持 /kill、/tp、/give、/gamerule、/setblock、/gamemode 和 /summon 等指令。
- 存档系统：保存地图、背包、玩家状态和怪物状态，也可以读取已有存档。
- 成就与统计：记录成就解锁、开箱、战斗、移动、食物、药水和录音带使用情况。

## 基本操作
- W/A/S/D：移动。
- K：攻击。
- O：打开箱子。
- E：打开物品栏。
- Q：吃食物。
- U：使用物品。
- P：查看成就。
- /：输入指令。
- 1：进入调试模式。
- R：返回主界面。

提示：按键可在游戏内的“按键绑定”选项中重新设置。

## 游戏流程
1. 启动游戏并选择开始游戏或读取存档。
2. 在主世界探索，开箱子并击败怪物获取资源。
3. 使用打火石激活下界传送门。
4. 在下界挑战更强的怪物，并获取末地相关资源。
5. 使用末地钥匙进入末地。
6. 完成探索目标并解锁相关成就。

## 项目结构
- Code/：游戏主逻辑、实体、地图、界面、存档与玩家实现。
- Lib/：主要游戏模块的头文件。
- Language/：多语言文本。
- Saves/：玩家存档与游戏设置。
- Soundtrack/：游戏音乐和音效。
- cmake-build-debug/：CMake 调试构建目录。

## 运行方式
方式一：打开项目并运行 Code/main.cpp。

方式二：直接运行：
- CITM_a0.9.1_s260808.exe
- cmake-build-debug/CITM_a0.9.1_s260808.exe

注意：本项目需要 Windows 控制台环境，并使用 windows.h、conio.h 等 Windows 控制台库。
如果小熊猫 C++ 中出现中文乱码，请在 main.cpp 中将：
SetConsoleOutputCP(65001);
改为：
SetConsoleOutputCP(936);

---

# CHESTS IN THE MAPS

## Project Introduction
CHESTS IN THE MAPS is a Minecraft-inspired adventure game built with C++ for the Windows console.
Players explore randomly generated maps, open chests, collect resources, defeat monsters, and continue their journey through the Nether and the End.

## Core Gameplay
- Explore randomly generated Overworld, Nether, and End maps containing walls, open spaces, chests, monsters, and portals.
- Move, attack, open chests, use items, and trade with the shop.
- Collect stone, coal, iron, gold, redstone, lapis lazuli, emeralds, and diamonds.
- Use Ender Pearls, healing potions, splash damage potions, flint and steel, tapes, and End Keys.
- Battle zombies, skeletons, lava zombies, blazes, burning skeletons, and endermen.
- Unlock achievements and explore the Nether, the End, the shop, and the save system.

## Game Systems
- Player system: health, hunger, money, inventory, and item use.
- Map system: random world generation, route generation, block rendering, and dimension switching.
- Monster system: melee and ranged enemies, tracking, attacks, and item drops.
- Shop system: buy and sell items with in-game money.
- Command system: supports /kill, /tp, /give, /gamerule, /setblock, /gamemode, and /summon.
- Save system: stores the map, inventory, player state, and monster state, with save loading support.
- Achievements and statistics: tracks unlocks, chest openings, combat, movement, food, potions, and tape usage.

## Controls
- W/A/S/D: Move.
- K: Attack.
- O: Open a chest.
- E: Open the inventory.
- Q: Eat food.
- U: Use an item.
- P: View achievements.
- /: Enter a command.
- 1: Enter debug mode.
- R: Return to the main screen.

You can rebind keys in the game's key-binding options.

## Game Flow
1. Start the game or load an existing save.
2. Explore the Overworld, open chests, and defeat monsters for resources.
3. Use flint and steel to activate the Nether portal.
4. Fight stronger Nether monsters and gather End-related resources.
5. Use an End Key to enter the End.
6. Complete exploration goals and unlock achievements.

## Project Structure
- Code/: Main game logic, entities, maps, UI, saves, and player implementation.
- Lib/: Header files for the main game modules.
- Language/: Localized text.
- Saves/: Player saves and game settings.
- Soundtrack/: Music and sound effects.
- cmake-build-debug/: CMake debug build files.

## How to Run
Option 1: Open the project and run Code/main.cpp.

Option 2: Run one of these executables:
- CITM_a0.9.1_s260808.exe
- cmake-build-debug/CITM_a0.9.1_s260808.exe

Note: This project requires a Windows console environment and uses Windows console libraries such as windows.h and conio.h.
If Chinese text appears garbled in Dev-C++ or a similar compiler, change:
SetConsoleOutputCP(65001);
to:
SetConsoleOutputCP(936);
