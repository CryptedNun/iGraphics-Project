#include "iGraphics.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "iSound.h"
#include "iFont.h"
#include <stdbool.h>

#if defined(_OPENMP)
  #include <omp.h>
#else
  #define omp_get_max_threads() 1
  #define omp_get_thread_num()  0
  #define omp_get_num_threads() 1
  static inline void omp_set_num_threads(int x) {(void)x;}
#endif

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define WORLD_WIDTH 6000
#define WORLD_HEIGHT 4000
// #define WORLD_WIDTH 4000
// #define WORLD_HEIGHT 600
#define V_Y_INITIAL 6.5
#define THORN_WIDTH 20
#define THORN_HEIGHT 40

// V_Y_INITIAL 6.5
// WORLD_WIDTH 6000
// WORLD_HEIGHT 1800
// Variables for gravitational influence
double v_y_i = 0;
double del_y = 0;
double gravity = 0.075;
double dt = 0.275;

int gameState = 0; // has huge influence on overall game and game designing

Image playButton, leaderboardButton, creditsButton, instructionsButton, exitButton, pauseButton, menuBackground, logo, ball, dyn_spike, spike, pop_ball, level_interface, checkpoint, checkpoint_catched, life, pauseMenu, passMenu, failMenu, credit_scene, instruction_manual;
Image closed_box, opened_box, leader_board, previous_game, enter_name, pass_menu;
Image saveButton, loadMenu;

//! Variable for ball lives.
int available_lives = 2;
int available_hoops = 0;
int total_remaining_hoops = 0;

double cameraX = 0, cameraY = 0;

double spawnX = 200, spawnY = 150;
double ballx = 200, bally = 150, ball_radius = 20;
double degree = 0;
double animate = 0;
int l = 100;
double velocity_x = .4;
double velocity_y = 1.5;
bool right = 0, left = 0, jump = 0, available_jump = false;
int i = 0;
bool upper_side_collision = false, lower_side_collision = false, left_side_collision = false, right_side_collision = false, collision = false;
// now we dont have work with all those bool functions but they are declared for further collision detection and control . we may need to use them later for controling balls

bool didBallPop = false;
double smallHoop_width = 10, smallHoop_height = 35;
double largeHoop_width = 20, largeHoop_height = 50;

// * Buttons for action: W or Spacebar for jumping, MOUSE_LEFT & MOUSE_RIGHT for movement

// ! Initialises a struct called "platform"riables for level transverrsal
int platform_starting_index = 0;
int platform_ending_index = 0;
#define level_one_starting_index 0
#define level_one_ending_index 22
#define level_two_starting_index 23;
#define level_two_ending_index 45
#define level_three_starting_index 46
#define level_three_ending_index 125 // level three is still incomplete

int hoop_starting_index = 0;
int hoop_ending_index = 0;
#define level_one_hoop_starting_index 0
#define level_one_hoop_ending_index 5
#define level_two_hoop_starting_index 6
#define level_two_hoop_ending_index 13
#define level_three_hoop_starting_index 14
#define level_three_hoop_ending_index 21

int trap_starting_index = 0;
int trap_ending_index = 0;
#define level_one__trap_starting_index 0
#define level_one_trap_ending_index 0
#define level_two_trap_starting_index 1
#define level_two_trap_ending_index 4
#define level_three_trap_starting_index 5
#define level_three_trap_ending_index 21

int thorn_starting_index = 0;
int thorn_ending_index = 0;
#define level_one_thorn_starting_index 0
#define level_one_thorn_ending_index 1
#define level_two_thorn_starting_index 4
#define level_two_thorn_ending_index 6
#define level_three_thorn_starting_index 7
#define level_three_thorn_ending_index 14

int live_starting_index = 0;
int live_ending_index = 0;
#define level_one_live_starting_index 0
#define level_one_live_ending_index 0
#define level_two_live_starting_index 1
#define level_two_live_ending_index 2
#define level_three_live_starting_index 3
#define level_three_live_ending_index 4

int checkpoint_starting_index = 0;
int checkpoint_ending_index = 0;
#define level_one_checkpoint_starting_index 0
#define level_one_checkpoint_ending_index 1
#define level_two_checkpoint_starting_index 2
#define level_two_checkpoint_ending_index 4
#define level_three_checkpoint_starting_index 5
#define level_three_checkpoint_ending_index 7
// now i am going to declare some variable to stop game mechanics while in game menu . These can essentially stop the iSetTimer function and stop the game

// sound related variables
int channel_1 = 0;
int channel_2 = 0;
int channel_3 = 0;

int cloud_annimation_index = 0;
int ballmove_timer_index = 0;
int movement_animation_index = 0;
int ball_pop_animation_index = 0;
// va

// variables for taking name of the player
char playerName[100] = "";
char displayName[100] = "";
int char_count = 0;

// file opening in global
int level_playing_now = 0;
bool previous_continue = false; // it is for checking if there is another unfinished game or not
bool level_1 = false;
bool level_2 = false; // checks which game level was unfinished
bool level_3 = false;
double time_level_1 = 0;
double time_level_2 = 0;
double time_level_3 = 0;
double level_1_memory_time = 0;
double level_2_memory_time = 0;
double level_3_memory_time = 0;
bool shame_1 = false;
bool shame_2 = false;
bool shame_3 = false;

// level complete mechanism
bool all_hoops_passed = false; // will be true only if it passes all hoops
bool level_complete = false;
double box_left_bottom_x = 0;
double box_left_bottom_y = 0;
double box_x_level_1 = 3960;
double box_y_level_1 = 40;
double box_x_level_2 = 5750; // for all cases box is 100 by 100
double box_y_level_2 = 1560;
double box_x_level_3 = 0;
double box_y_level_3 = 2740;

// file opening closing pointers
FILE *leaderboardopen, *read_write, *reopenleaderboard, *reopegametext, *saveFile;

// for taking name
bool name_taken = false;
char player_name[100];
char ch; //(passes the character from key)
int counter = 0;

struct platform
{
    double x;
    double y;
    double width;
    double height;
};

struct live
{
    double x;
    double y;
    bool didBallPass;
};

struct check_point
{
    double x;
    double y;
    bool didBallPass;
};

// ! Initialises a struct called "trap"
struct trap
{
    double x1; // Left(x)/Lower(y) Extreme Coordinate
    double y1;
    double x2; // Right(x)/Upper(y) Extreme Coordinate
    double y2;
    double x; // Starting & Updating Coordinate
    double y;
    double dx; // Speed
    double dy;
};

// ! Initialises a struct called "hoop" (elliptical level markers)
// ? Small hoop: a=10, b=35.
// ? Large hoop: a=20, b=50.
struct hoop
{
    double x;
    double y;
    double width;
    double height;
    bool didBallPass; //? Did the ball pass through hoop? If yes, grey color. Otherwise yellow.
};

// TODO: Implement, utilise and draw "Spikes"
// ! Initialises a struct called "spike"
struct thorn
{
    double x;
    double y;
};
// this is for collecting and handeling leaderboard things
struct leaderboard
{
    char name[100];
    double time_for_level_1;
    double time_for_level_2;
    double time_for_level_3;
    double total_time;
};
leaderboard memory[8];
leaderboard current_data;
leaderboard tempN;

// time counting now
clock_t time_starting, time_ending;
double time_diff = 0;

live lives[] = {
    {2830, 260, false},

    {950, 190, false},
    {4750, 410, false},

    {5800, 300, false},
    {5850, 3000, false}};

check_point checkpoints[] = {
    {2000, 360, false},
    {3600, 110, false},

    {3600, 260, false},
    {4500, 860, false},
    {4500, 1600, false},

    {5700, 3000, false},
    {5885, 295, false},
    {2360, 1800, false}};

platform platforms[] = {
    {0.0, 0.0, 4000.0, 40.0},
    {0.0, 560.0, 4000.0, 40.0},
    {0.0, 40.0, 40.0, 520.0},
    {3960.0, 140.0, 40.0, 520.0},
    {200.0, 150.0, 120.0, 410.0},
    {450.0, 40.0, 60.0, 160.0},
    {620.0, 170.0, 150.0, 390.0},
    {910.0, 40.0, 50.0, 110.0},
    {910.0, 150.0, 170.0, 40.0},
    {1160.0, 150.0, 120.0, 40.0},
    {1360.0, 150.0, 170.0, 40.0},
    {1480.0, 40.0, 50.0, 110.0},
    {1160.0, 400.0, 120.0, 50.0},
    {1640.0, 170.0, 120.0, 390.0},
    {2240.0, 170.0, 120.0, 390.0},
    {2480.0, 40.0, 60.0, 160.0},
    {2650.0, 150.0, 60.0, 410.0},
    {2820.0, 40.0, 60.0, 160.0},
    {2980.0, 150.0, 60.0, 410.0},
    {3150.0, 40.0, 60.0, 160.0},
    {3400.0, 40.0, 120.0, 150.0},
    {3600.0, 150.0, 60.0, 410.0},
    {3730.0, 40.0, 120.0, 150.0}, // end of  level one at index 22

    {0, 0, 6000, 60},
    {0, 540, 5680, 60},
    {0, 60, 60, 480},
    {4440, 600, 60, 1200},
    {4500, 1740, 1500, 60},
    {5940, 60, 60, 1680},
    {800, 60, 60, 200},
    {800, 260, 350, 60},
    {1300, 240, 120, 300},
    {1600, 60, 100, 200},
    {2100, 60, 150, 200},
    {3250, 180, 120, 360},
    {3850, 60, 120, 150},
    {3850, 340, 120, 200},
    {4400, 60, 100, 190},
    {5050, 60, 100, 190},
    {5750, 260, 190, 60},
    {4840, 1090, 1100, 60},
    {4500, 1350, 1100, 60},
    {4500, 940, 120, 60},
    {4800, 600, 100, 190},
    {5220, 600, 100, 190},
    {5700, 1500, 200, 60}, // end of lvl2

    {0, 0, 6000, 60},
    {0, 60, 60, 480},
    {590, 60, 50, 200},
    {0, 540, 2300, 60},
    {800, 340, 50, 200},
    {1020, 60, 50, 200},
    {0, 2680, 2300, 60},
    {0, 2840, 60, 1160},
    {4800, 540, 1200, 60},
    {4800, 2680, 1200, 60},
    {5940, 2740, 60, 1260},
    {60, 3940, 5880, 60},
    {5940, 60, 60, 480},
    {2310, 60, 50, 160},
    {2310, 360, 50, 180},
    {2360, 1600, 350, 60},
    {3020, 1600, 350, 60},
    {3680, 1600, 350, 60},
    {4340, 1600, 400, 60},
    {2360, 540, 350, 60},
    {3020, 540, 350, 60},
    {3680, 540, 350, 60},
    {4340, 540, 400, 60},
    {2710, 740, 350, 60},
    {3370, 740, 350, 60},
    {4030, 740, 350, 60},
    {2360, 950, 350, 60},
    {3020, 950, 350, 60},
    {3680, 950, 350, 60},
    {4340, 950, 400, 60},
    {2710, 1160, 350, 60},
    {3370, 1160, 350, 60},
    {4030, 1160, 350, 60},
    {3100, 1380, 350, 60},
    {2490, 1380, 350, 60},
    {3750, 1380, 350, 60},
    {4280, 1380, 350, 60},
    {2650, 1790, 60, 60},
    {2980, 1790, 60, 60},
    {3280, 1790, 60, 60},
    {3560, 1790, 60, 60},
    {3890, 1790, 60, 60},
    {4190, 1790, 60, 60},
    {4490, 1790, 60, 60},
    {2490, 1970, 60, 60},
    {2820, 1970, 60, 60},
    {3120, 1970, 60, 60},
    {3400, 1970, 60, 60},
    {3730, 1970, 60, 60},
    {4030, 1970, 60, 60},
    {4330, 1970, 60, 60},
    {2650, 2200, 60, 60},
    {2980, 2200, 60, 60},
    {3280, 2200, 60, 60},
    {3560, 2200, 60, 60},
    {3890, 2200, 60, 60},
    {4190, 2200, 60, 60},
    {4490, 2200, 60, 60},
    {2490, 2440, 60, 60},
    {2820, 2440, 60, 60},
    {3120, 2440, 60, 60},
    {3400, 2440, 60, 60},
    {3730, 2440, 60, 60},
    {4030, 2440, 60, 60},
    {4330, 2440, 60, 60},
    {4490, 2590, 60, 60},
    {4700, 3200, 1050, 60},
    {60, 3240, 1050, 60},
    {3110, 3450, 350, 60},
    {2500, 3510, 350, 60},
    {3760, 3510, 350, 60},
    {4290, 3450, 350, 60},
    {2970, 2930, 350, 60},
    {2360, 2990, 350, 60},
    {3620, 2990, 350, 60},
    {4150, 2930, 450, 60},
    {1150, 2960, 350, 60},
    {2300, 540, 60, 2200},
    {4740, 540, 60, 2200},
    {2800, 280, 60, 60}

};

hoop hoops[] = {
    {265.0, 80.0, 10, 40, false},
    {1220.0, 230.0, 10, 40, false},
    {2680.0, 80.0, 10, 40, false},
    {3010.0, 80.0, 10, 40, false},
    {3560.0, 205.0, 40, 10, false},
    {3700.0, 205.0, 40, 10, false}, // level one ending index at 5

    {980, 360, 10, 40, false},
    {1640, 300, 10, 40, false},
    {3300, 100, 10, 40, false},
    {3900, 250, 10, 40, false},
    {4440, 300, 10, 40, false},
    {5250, 830, 10, 40, false},
    {5400, 1450, 10, 40, false},
    {2850, 350, 10, 40, false}, // level two ending index at 13

    {2330, 255, 10, 40, false},
    {5800, 150, 10, 40, false},
    {4700, 120, 10, 40, false},
    {5200, 3360, 10, 40, false},
    {5750, 2800, 10, 40, false},
    {3350, 3570, 10, 40, false},
    {150, 3360, 10, 40, false},
    {580, 2800, 10, 40, false}

};

// trap traps[] = {
//     {1010, 90, 1430, 90, 900, 80, .08, .08}
// };

trap traps[] = {
    {1010, 90, 1430, 90, 900, 80, .08, .08}, // level one starting and ending at 0

    {110, 110, 110, 450, 110, 120, .5, .5}, // starting of level two at the index of 1
    {2500, 110, 2500, 450, 2500, 120, .5, .5},
    {2850, 110, 2850, 450, 2850, 240, .5, .5},
    {3100, 110, 3100, 450, 3100, 360, .5, .5}, // elding of level two hoop at 4

    {490, 110, 490, 490, 490, 110, .5, .5},
    {690, 110, 690, 490, 690, 110, .5, .5},
    {900, 110, 900, 490, 900, 110, .5, .5},
    {1390, 110, 1390, 490, 1390, 110, .5, .5},
    {1490, 110, 1490, 490, 1490, 490, .5, .5},
    {1590, 110, 1590, 490, 1590, 110, .5, .5},
    {1690, 110, 1690, 490, 1690, 490, .5, .5},
    {1790, 110, 1790, 490, 1790, 110, .5, .5},
    {1890, 110, 1890, 490, 1890, 490, .5, .5},
    {5060, 310, 5060, 490, 5060, 490, .5, .5},
    {5060, 110, 5060, 290, 5060, 290, .5, .5},
    {5580, 310, 5580, 490, 5580, 310, .5, .5},
    {5580, 110, 5580, 290, 5580, 110, .5, .5},
    {4750, 3350, 5700, 3350, 4750, 3350, .5, .5},
    {400, 3350, 1160, 3350, 400, 3350, .5, .5},
    {400, 2790, 400, 3190, 400, 2790, .5, .5},
    {700, 2790, 700, 3190, 700, 2790, .5, .5}};

// 0, 2740 of exit coord

thorn thorns[] = {
    {1900, 40},
    {2100, 40},
    {400, 40},
    {3350, 40}, // ending if level one throrn  at index 3

    {720, 60}, // starting of level two throns at index 4
    {5670, 60},
    {5050, 600}, // ending of level two throns at index 6

    {3750, 2500},
    {3310, 2260},
    {4060, 2030},
    {3000, 1850},
    {3760, 2030},
    {3300, 60},
    {3600, 60},
    {3900, 60}};

int number_of_platforms = 22;
int number_of_hoops = 8;
int number_of_traps = 4;
// TODO: Initialise the below variable after constructing spike code
int number_of_thorns = 3;
int number_of_lives = 2;

void updateCamera()
{ // ! Sliding Window Camera
    cameraX = ballx - SCREEN_WIDTH / 2;
    cameraY = bally - SCREEN_HEIGHT / 2;

    // Clamp camera within world bounds
    if (cameraX < 0)
        cameraX = 0;
    if (cameraY < 0)
        cameraY = 0;
    if (cameraX > WORLD_WIDTH - SCREEN_WIDTH)
        cameraX = WORLD_WIDTH - SCREEN_WIDTH;
    if (cameraY > WORLD_HEIGHT - SCREEN_HEIGHT)
        cameraY = WORLD_HEIGHT - SCREEN_HEIGHT;
}

void drawCloud(int x, int y)
{                             // ! Draws Cloud(s)
    iSetColor(255, 255, 255); // White cloud

    iFilledCircle(x, y, 25);
    iFilledCircle(x - 20, y - 5, 22);
    iFilledCircle(x + 20, y - 5, 22);
    iFilledCircle(x - 10, y + 10, 20);
    iFilledCircle(x + 10, y + 10, 20);

    // Optional: base flattening
    iFilledEllipse(x, y - 10, 30, 10);
}


void drawTrap()
{ // all square-shaped trap of length l = 100, moving.
    // 1) Draw using current positions (keep visual order identical)
    for (int i = trap_starting_index; i <= trap_ending_index; i++)
    {
        double tx = traps[i].x;
        double ty = traps[i].y;
        iShowLoadedImage(tx - l / 2 - cameraX, ty - l / 2 - cameraY, &dyn_spike);
    }

    // 2) Compute next positions in parallel, then commit.
    int s = trap_starting_index;
    int e = trap_ending_index;
    int n = (e >= s) ? (e - s + 1) : 0;
    if (n <= 0) return;

    // Temporary buffers
    double* NX = (double*)malloc(sizeof(double) * n);
    double* NY = (double*)malloc(sizeof(double) * n);
    double* NDX = (double*)malloc(sizeof(double) * n);
    double* NDY = (double*)malloc(sizeof(double) * n);
    if (!NX || !NY || !NDX || !NDY) {
        // Fallback: single-thread in-place if allocation fails
        for (int i = s; i <= e; i++) {
            traps[i].x += traps[i].dx;
            traps[i].y += traps[i].dy;

            if (traps[i].x < traps[i].x1 || traps[i].x > traps[i].x2)
            {
                if (traps[i].x < traps[i].x1) traps[i].x = traps[i].x1;
                else                           traps[i].x = traps[i].x2;
                traps[i].dx *= -1;
            }
            if (traps[i].y < traps[i].y1 || traps[i].y > traps[i].y2)
            {
                if (traps[i].y < traps[i].y1) traps[i].y = traps[i].y1;
                else                           traps[i].y = traps[i].y2;
                traps[i].dy *= -1;
            }
        }
        if (NX) free(NX); if (NY) free(NY); if (NDX) free(NDX); if (NDY) free(NDY);
        return;
    }

    // Parallel update (independent per trap)
    #if defined(_OPENMP)
    #pragma omp parallel for schedule(static)
    #endif
    for (int k = 0; k < n; ++k)
    {
        int i = s + k;

        double nx = traps[i].x + traps[i].dx;
        double ny = traps[i].y + traps[i].dy;
        double ndx = traps[i].dx;
        double ndy = traps[i].dy;

        if (nx < traps[i].x1 || nx > traps[i].x2)
        {
            if (nx < traps[i].x1) nx = traps[i].x1;
            else                   nx = traps[i].x2;
            ndx *= -1;
        }
        if (ny < traps[i].y1 || ny > traps[i].y2)
        {
            if (ny < traps[i].y1) ny = traps[i].y1;
            else                   ny = traps[i].y2;
            ndy *= -1;
        }

        NX[k] = nx; NY[k] = ny; NDX[k] = ndx; NDY[k] = ndy;
    }

    // Commit sequentially to keep exact determinism for readers
    for (int k = 0; k < n; ++k)
    {
        int i = s + k;
        traps[i].x  = NX[k];
        traps[i].y  = NY[k];
        traps[i].dx = NDX[k];
        traps[i].dy = NDY[k];
    }

    free(NX); free(NY); free(NDX); free(NDY);
}

    void drawPlatform()
    {
        for (int i = platform_starting_index; i <= platform_ending_index; i++)
        {
            iFilledRectangle(platforms[i].x - cameraX, platforms[i].y - cameraY, platforms[i].width, platforms[i].height);
        }
    }

    void drawStripesVertical(void)
    {
        for (int i = platform_starting_index; i <= platform_ending_index; i++)
        {
            double checked_x = platforms[i].x,
                   checked_y = platforms[i].y,
                   checked_width = 5,
                   checked_height = 20;

            for (int ny = 0; ny * 20 < platforms[i].height; ny++)
            {
                if ((ny + 1) * 20 > platforms[i].height)
                {

                    //! This commented code had a bug.
                    //! checked_height = platforms[i].height - (ny - 1) * 20;

                    checked_height = platforms[i].height - ny * 20;
                }
                else
                {
                    checked_height = 20;
                }

                for (int nx = 0; nx * 30 < platforms[i].width; nx++)
                {
                    if (ny % 2 == 0)
                    {
                        checked_x = nx * 30 + platforms[i].x;
                        checked_y = ny * 20 + platforms[i].y;

                        iFilledRectangle(checked_x - cameraX, checked_y - cameraY, checked_width, checked_height);
                        iFilledRectangle(platforms[i].x - cameraX, checked_y - 2.5 - cameraY, platforms[i].width, 5);

                        if (checked_y != platforms[i].y)
                        {
                            iFilledRectangle(platforms[i].x - cameraX, checked_y - 2.5 - cameraY - 20, platforms[i].width, 5);
                        }
                    }
                    else
                    {
                        if (nx * 30 + 15 < platforms[i].width)
                        {
                            checked_x = nx * 30 + platforms[i].x + 15;
                            checked_y = ny * 20 + platforms[i].y;

                            iFilledRectangle(checked_x - cameraX, checked_y - cameraY, checked_width, checked_height);
                            iFilledRectangle(platforms[i].x - cameraX, checked_y - 2.5 - cameraY, platforms[i].width, 5);

                            if (checked_y != platforms[i].y)
                            {
                                iFilledRectangle(platforms[i].x - cameraX, checked_y - 2.5 - cameraY - 20, platforms[i].width, 5);
                            }
                            else
                            {
                                // TODO: empty else, could be removed or commented if unused
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }
            }
        }
    }

    void drawLive()
    {
        for (int i = live_starting_index; i <= live_ending_index; i++)
        {
            if (!lives[i].didBallPass)
                iShowLoadedImage(lives[i].x - cameraX, lives[i].y - cameraY, &life);
        }
    }

    void drawCheckpoint()
    {
        for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
        {
            if (!checkpoints[i].didBallPass)
            {
                iShowLoadedImage(checkpoints[i].x - cameraX, checkpoints[i].y - cameraY, &checkpoint);
            }
            else
            {
                iShowLoadedImage(checkpoints[i].x - cameraX, checkpoints[i].y - cameraY, &checkpoint_catched);
            }
        }
    }

    void drawHoop()
    {
        for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
        {
            if (hoops[i].didBallPass)
            {
                iSetColor(128, 128, 128);
            }
            else
            {
                iSetColor(245, 165, 5);
            }

            iEllipse(hoops[i].x - cameraX, hoops[i].y - cameraY, hoops[i].width, hoops[i].height, 20);
        }
    }

    //! spikeWidth = 20, spikeHeight = 40.
    void drawSpike()
    {
        // TODO: Write code for rendering spikes
        for (int i = thorn_starting_index; i <= thorn_ending_index; i++)
        {
            iShowLoadedImage2(thorns[i].x - cameraX, thorns[i].y - cameraY, &spike, THORN_WIDTH, THORN_HEIGHT);
        }
    }
    void drawBox()
    {
        if (!all_hoops_passed)
        {
            iShowLoadedImage2(box_left_bottom_x - cameraX, box_left_bottom_y - cameraY, &closed_box, 100, 100);
        }
        if (all_hoops_passed)
        {
            iShowLoadedImage2(box_left_bottom_x - cameraX, box_left_bottom_y - cameraY, &opened_box, 100, 100);
        }
    }

    // TODO: Create gameStates, if(gameState <= 5) call gameStateRender to render menus, else run game.
    // TODO: 0 -> mainmenu, 1 -> Play, 2 -> leaderboard, 3 -> Contributions, 4 -> Instructions, 5 -> Exit, 6 -> level play,
    //! 7 -> PauseMenu, 8 -> FailMenu, 9 -> PassMenu
    void leader_board_save_sort()
    {
        bool flag = false;
        leaderboard tempm;
        memory[7] = current_data;
        for (int i = 0; i < 7; i++)
        {
            if (strcmp(memory[i].name, current_data.name) == 0)
            {
                if (memory[i].total_time > memory[7].total_time)
                {
                    memory[i] = memory[7];
                    memory[7].total_time = 999999999;
                }
                else
                {
                    memory[7].total_time = 999999999;
                }
            }
        }

        // now lets sort it
        for (int i = 0; i < 8 - 1; i++)
        {
            for (int j = i + 1; j < 8; j++)
            {
                if (memory[i].total_time > memory[j].total_time)
                {
                    tempN = memory[i];
                    memory[i] = memory[j]; // swap
                    memory[j] = tempN;
                }
            }
        }
        for (int i = 0; i < 7; i++)
        {
            printf("%s %lf %lf %lf %lf\n", memory[i].name, memory[i].time_for_level_1, memory[i].time_for_level_2, memory[i].time_for_level_3, memory[i].total_time);
        }
        // now lets write the leaderboard again
    }
    void exit_game()
    {
        leaderboardopen = freopen("leaderboard.txt", "w", leaderboardopen); // clears the file
        leader_board_save_sort();
        printf("Before saving game .\n");
        for (int i = 0; i < 7; i++)
        {
            printf("%s %lf %lf %lf %lf\n", memory[i].name, memory[i].time_for_level_1, memory[i].time_for_level_2, memory[i].time_for_level_3, memory[i].total_time);
        }
        // now lets write the leaderboard again
        for (int i = 0; i < 7; i++)
        {
            fprintf(leaderboardopen, "%s %lf %lf %lf %lf\n", memory[i].name, memory[i].time_for_level_1, memory[i].time_for_level_2, memory[i].time_for_level_3, memory[i].total_time);
        }
        fclose(leaderboardopen);
        read_write = fopen("read_write.txt", "w");
        fprintf(read_write, "0\n");
        fclose(read_write);
        exit(0);
    }
    void gameStateRender()
    {
        // iShowLoadedImage2(0, 0, &menuBackground, 800, 600);

        switch (gameState)
        {
        case 0:
            // Render the main menu's buttons;
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);

            iShowLoadedImage2(520, 340, &playButton, 240, 60);
            iShowLoadedImage2(520, 270, &leaderboardButton, 240, 60);
            iShowLoadedImage2(520, 200, &creditsButton, 240, 60);
            iShowLoadedImage2(520, 130, &instructionsButton, 240, 60);
            iShowLoadedImage2(520, 60, &exitButton, 240, 60);
            iShowLoadedImage2(460, 325, &logo, 350, 350);

            iPauseTimer(cloud_annimation_index);
            iPauseTimer(ball_pop_animation_index);
            iPauseTimer(ballmove_timer_index);
            iPauseTimer(movement_animation_index);
            break;

        case 1:
            // Render the Level Selection Menu after "Play", also progress saved in save file.
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);

            iShowLoadedImage2(0, 0, &level_interface, 800, 600);
            iTextBold(547, 50, "LEVEL 1", GLUT_BITMAP_TIMES_ROMAN_24);
            iTextBold(139, 118, "LEVEL 2", GLUT_BITMAP_TIMES_ROMAN_24);
            iTextBold(550, 300, "LEVEL 3", GLUT_BITMAP_TIMES_ROMAN_24);
            break;

        case 2:
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);
            iShowLoadedImage2(0, 0, &leader_board, 800, 600);
            iSetColor(0, 0, 0);
            for (int i = 0; i < 7; i++)
            {
                char lvl_1[50], lvl_2[50], lvl_3[50], total[50];
                sprintf(lvl_1, "%.2f", memory[i].time_for_level_1);
                sprintf(lvl_2, "%.2f", memory[i].time_for_level_2);
                sprintf(lvl_3, "%.2f", memory[i].time_for_level_3);
                sprintf(total, "%.2f", memory[i].total_time);
                iText(130, 445 - i * 55, memory[i].name, GLUT_BITMAP_HELVETICA_18);
                iText(130 + 140, 445 - i * 55, lvl_1, GLUT_BITMAP_HELVETICA_18);
                iText(130 + 2 * 140, 445 - i * 55, lvl_2, GLUT_BITMAP_HELVETICA_18);
                iText(130 + 3 * 140, 445 - i * 55, lvl_3, GLUT_BITMAP_HELVETICA_18);
                iText(130 + 4 * 140, 445 - i * 55, total, GLUT_BITMAP_HELVETICA_18);
            }
            iShowLoadedImage2(520, 10, &exitButton, 240, 60);
            // Render the Leaderboards from save file.
            break;

        case 3:
            iShowLoadedImage2(0, 0, &credit_scene, 800, 600);
            iShowLoadedImage2(520, 60, &exitButton, 240, 60);
            break;

        case 4:
            iShowLoadedImage2(0, 0, &instruction_manual, 800, 600);
            iShowLoadedImage2(520, 60, &exitButton, 240, 60);
            // Render the Instructions page

            break;

        case 5:
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);

            exit_game();
            break;

        //! Level gameState
        case 6:
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);

            iResumeTimer(cloud_annimation_index);
            iResumeTimer(ball_pop_animation_index);
            iResumeTimer(ballmove_timer_index);
            iResumeTimer(movement_animation_index);
            // 1. Sky background
            iSetColor(135, 206, 235); // Sky blue
            iFilledRectangle(0, 0, 800, 600);
            iSetColor(29, 133, 79);

            // 2. Draw multiple clouds
            drawCloud(100 - animate, 500);
            drawCloud(250 - animate, 550);
            drawCloud(400 - animate, 520);
            drawCloud(600 - animate, 530);

            iSetColor(133, 4, 4);
            drawPlatform();

            iSetColor(247, 247, 247);
            drawStripesVertical();

            iSetColor(3, 5, 135);
            drawTrap();

            drawHoop();

            drawLive();

            drawCheckpoint();

            drawSpike();

            drawBox();

            char str[4];
            sprintf(str, "x%02d", available_lives);
            iShowLoadedImage2(25, 560, &ball, 20, 20);
            iSetColor(0, 0, 0);
            iText(50, 560, str, GLUT_BITMAP_TIMES_ROMAN_24);

            sprintf(str, "x%02d", available_hoops);
            iSetColor(255, 255, 0);
            iEllipse(120, 570, 4, 16);
            iSetColor(0, 0, 0);
            iText(130, 560, str, GLUT_BITMAP_TIMES_ROMAN_24);

            iShowLoadedImage(760, 560, &pauseButton);
            iSetColor(0, 0, 0);
            char string[100];
            sprintf(string, "%lf", (double)(((clock() - time_starting) / CLOCKS_PER_SEC)) + level_1_memory_time + level_2_memory_time + level_3_memory_time);
            iText(635, 575, string, GLUT_BITMAP_HELVETICA_18);

            iSetColor(255, 0, 0);

            if (didBallPop)
            {
                iShowLoadedImage(ballx - cameraX - 20, bally - cameraY - 20, &pop_ball);
            }
            else
            {
                iFilledCircle(ballx - cameraX, bally - cameraY, ball_radius);
                iRotate(ballx - cameraX, bally - cameraY, degree);
                iShowLoadedImage(ballx - 20 - cameraX, bally - 20 - cameraY, &ball);
                iUnRotate();
            }
            break;

        case 7:
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);

            iShowLoadedImage(130, 100, &pauseMenu);
            iShowLoadedImage(365, 195, &saveButton);

            break;

        case 8:
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);

            iShowLoadedImage(100, 100, &failMenu);
            break;

        case 9: // shows pass menu
            // iShowLoadedImage2(0, 0, &menuBackground, 800, 600);
            all_hoops_passed = false;
            level_complete = false;
            iShowLoadedImage2(0, 0, &menuBackground, 800, 600);
            iShowLoadedImage(100, 100, &pass_menu);

            break;
        case 10: // Save gamestate
            iShowLoadedImage(0, 0, &loadMenu);
            break;
        case 11: // shows name taking menu
            iShowLoadedImage2(0, 0, &enter_name, 800, 600);
            iShowLoadedImage2(520, 10, &exitButton, 240, 60);
            // iSetColor(0,0,255);
            // iFilledRectangle(109,256,585,110);
            iSetColor(255, 255, 255);
            iShowText(200, 290, player_name, "assets/fonts/arial.ttf", 48);
            break;
        }
    }

    void save()
    {
        if (level_playing_now == 1)
        {
            level_1_memory_time = (double)(clock() - time_starting) / CLOCKS_PER_SEC;
        }
        else
        {
            level_1_memory_time = 0;
        }
        if (level_playing_now == 2)
        {
            level_2_memory_time = (double)(clock() - time_starting) / CLOCKS_PER_SEC;
        }
        else
        {
            level_2_memory_time = 0;
        }
        if (level_playing_now == 3)
        {
            level_3_memory_time = (double)(clock() - time_starting) / CLOCKS_PER_SEC;
        }
        else
        {
            level_3_memory_time = 0;
        }
        read_write = fopen("read_write.txt", "w");
        fprintf(read_write, "1\n");
        fprintf(read_write, "%s\n", current_data.name);
        if (level_playing_now == 1)
        {
            fprintf(read_write, "level_1 1\n");
            fprintf(read_write, "level_2 0\n");
            fprintf(read_write, "level_3 0\n");
        }
        else if (level_playing_now == 2)
        {
            fprintf(read_write, "level_1 0\n");
            fprintf(read_write, "level_2 1\n");
            fprintf(read_write, "level_3 0\n");
        }
        else if (level_playing_now == 3)
        {
            fprintf(read_write, "level_1 0\n");
            fprintf(read_write, "level_2 0\n");
            fprintf(read_write, "level_3 1\n");
        }
        fprintf(read_write, "level_1_time %lf\n", current_data.time_for_level_1);
        fprintf(read_write, "level_2_time %lf\n", current_data.time_for_level_2);
        fprintf(read_write, "level_3_time %lf\n", current_data.time_for_level_3);
        fprintf(read_write, "level_1_memory_time %lf\n", level_1_memory_time);
        fprintf(read_write, "level_2_memory_time %lf\n", level_2_memory_time);
        fprintf(read_write, "level_3_memory_time %lf\n", level_3_memory_time);
        for (int i = 0; i < 22; i++)
        {
            fprintf(read_write, "hoop %d %d\n", i, hoops[i].didBallPass);
        }
        for (int i = 0; i < 5; i++)
        {
            fprintf(read_write, "lives %d %d\n", i, lives[i].didBallPass);
        }
        for (int i = 0; i < 8; i++)
        {
            fprintf(read_write, "checkpoint %d %d\n", i, checkpoints[i].didBallPass);
        }
        fprintf(read_write, "ballX %lf\n", ballx);
        fprintf(read_write, "ballY %lf\n", bally);
        fprintf(read_write, "available_lines %d\n", available_lives);
        fprintf(read_write, "available_hoops %d\n", available_hoops);
        fclose(read_write);
        exit(0);
    }
    void animated()
    {
        animate += 1.0;
        if (animate >= SCREEN_WIDTH)
        {
            animate = 0;
        }

        if (right)
            degree -= 8.594367 / 2.2;
        else if (left)
            degree += 8.594367 / 2.2;
        if (degree >= 360 || degree <= -360)
        {
            degree = 0;
        }
    }

    void iDraw()
    {
        iClear();

        // TODO: Completely Implement gameStateRender() here.

        gameStateRender();

        iSetColor(0, 0, 255);
        iFilledRectangle(8, 8, 70, 14);
        iSetColor(0, 255, 0);
        iShowSpeed(10, 10);
        // iSetTransparentColor(255,255,255,1.0);
        iSetColor(255, 255, 0);
    }

    void iMouseMove(int mx, int my)
    {
    }

    void iMouseDrag(int mx, int my)
    {
    }
    void flush()
    {
        available_lives = 2;
        available_hoops = 0;
        spawnX = 200, spawnY = 150, ballx = 200, bally = 150;

        //? Reset The Data of the level
        for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
        {
            hoops[i].didBallPass = false;
        }

        for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
        {
            checkpoints[i].didBallPass = false;
        }

        for (int i = live_starting_index; i <= live_ending_index; i++)
        {
            lives[i].didBallPass = false;
        }
    }
    void iMouse(int button, int state, int mx, int my)
    {
        if (gameState == 0)
        {
            if (mx >= 520 && mx <= 520 + 240 && my >= 340 && my <= 340 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                if (previous_continue)
                    gameState = 10;
                else
                    gameState = 11; // for tapping the play button and then it will show the level diagram
            }

            if (mx >= 520 && mx <= 520 + 240 && my >= 200 && my <= 200 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 3; // for showing credit
            }

            if (mx >= 520 && mx <= 520 + 240 && my >= 60 && my <= 60 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 5; // for exiting the game completely
            }
            if (mx >= 520 && mx <= 520 + 240 && my >= 130 && my <= 130 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 4;
                // for instruction designing
            }
            if (mx >= 520 && mx <= 760 && my >= 270 && my <= 330 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 2;
            }
        }
        if (gameState == 3 || gameState == 4)
        {
            if (mx >= 520 && mx <= 520 + 240 && my >= 60 && my <= 60 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 0; // if it is in credit menu and it wants to exit then instead of pausing the game it goes back to previous menu
            }
        }
        if (gameState == 2)
        {
            if (mx >= 520 && mx <= 520 + 240 && my >= 10 && my <= 10 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 0; // if it is in credit menu and it wants to exit then instead of pausing the game it goes back to previous menu
            }
        }
        if (gameState == 1)
        {
            if (level_1)
            {
                goto here_1;
            }
            if (level_2)
            {
                goto here_2;
            }
            if (level_3)
            {
                goto here_3;
            }
            if ((mx >= 500 && mx <= 700) && (my >= 0 && my <= 250) && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                // level one
                ballx = 200, bally = 150;
                flush();
                previous_continue = false;
            here_1:
                if (previous_continue)
                {
                    time_starting = clock() - level_2_memory_time;
                }
                else
                {
                    time_starting = clock();
                }
                level_playing_now = 1;

                box_left_bottom_x = box_x_level_1;
                box_left_bottom_y = box_y_level_1;
                platform_starting_index = level_one_starting_index;
                platform_ending_index = level_one_ending_index;
                hoop_starting_index = level_one_hoop_starting_index;
                hoop_ending_index = level_one_hoop_ending_index;
                trap_starting_index = level_one__trap_starting_index;
                trap_ending_index = level_one_trap_ending_index;
                thorn_starting_index = level_one_thorn_starting_index;
                thorn_ending_index = level_one_thorn_ending_index;
                live_starting_index = level_one_live_starting_index;
                live_ending_index = level_one_live_ending_index;
                checkpoint_starting_index = level_one_checkpoint_starting_index;
                checkpoint_ending_index = level_one_checkpoint_ending_index;

                available_hoops = 0;
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    if (!hoops[i].didBallPass)
                    {
                        available_hoops++;
                    }
                }
                gameState = 6;
            }
            if ((mx >= 90 && mx <= 300) && (my >= 70 && my <= 290) && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                // level two
                ballx = 200, bally = 150;
                flush();
                previous_continue = false;
            here_2:
                if (previous_continue)
                {
                    time_starting = clock() - level_2_memory_time;
                }
                else
                {
                    time_starting = clock();
                }
                level_playing_now = 2;

                box_left_bottom_x = box_x_level_2;
                box_left_bottom_y = box_y_level_2;
                platform_starting_index = level_two_starting_index;
                platform_ending_index = level_two_ending_index;
                hoop_starting_index = level_two_hoop_starting_index;
                hoop_ending_index = level_two_hoop_ending_index;
                trap_starting_index = level_two_trap_starting_index;
                trap_ending_index = level_two_trap_ending_index;
                thorn_starting_index = level_two_thorn_starting_index;
                thorn_ending_index = level_two_thorn_ending_index;
                live_starting_index = level_two_live_starting_index;
                live_ending_index = level_two_live_ending_index;
                checkpoint_starting_index = level_two_checkpoint_starting_index;
                checkpoint_ending_index = level_two_checkpoint_ending_index;

                available_hoops = 0;
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    if (!hoops[i].didBallPass)
                    {
                        available_hoops++;
                    }
                }
                gameState = 6;
            }
            if (mx >= 530 && mx <= 650 && my >= 285 && my <= 360 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                // level three
                ballx = 200, bally = 150;
                flush();
                previous_continue = false;
            here_3:
                if (previous_continue)
                {
                    time_starting = clock() - level_2_memory_time;
                }
                else
                {
                    time_starting = clock();
                }

                level_playing_now = 3;

                box_left_bottom_x = box_x_level_3;
                box_left_bottom_y = box_y_level_3;

                platform_starting_index = level_three_starting_index;
                platform_ending_index = level_three_ending_index;
                trap_starting_index = level_three_trap_starting_index;
                trap_ending_index = level_three_trap_ending_index;
                thorn_starting_index = level_three_thorn_starting_index;
                thorn_ending_index = level_three_thorn_ending_index;
                checkpoint_starting_index = level_three_checkpoint_starting_index;
                checkpoint_ending_index = level_three_checkpoint_ending_index;
                live_starting_index = level_three_live_starting_index;
                live_ending_index = level_three_live_ending_index;
                hoop_starting_index = level_three_hoop_starting_index;
                hoop_ending_index = level_three_hoop_ending_index;

                available_hoops = 0;
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    if (!hoops[i].didBallPass)
                    {
                        available_hoops++;
                    }
                }
                gameState = 6;
            }
        }

        if (gameState == 6)
        {
            if (mx >= 760 && mx <= 800 && my >= 560 && my <= 600 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 7;
            }
        }

        if (gameState == 7)
        {
            if (mx >= 365 && mx <= 625 && my >= 325 && my <= 440 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 6;
            }
            else if (mx >= 200 && mx <= 315 && my >= 150 && my <= 270 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) // for reseting and goinng to mainmenu
            {
                available_lives = 2;
                available_hoops = 0;
                spawnX = 200, spawnY = 150, ballx = 200, bally = 150;

                //? Reset The Data of the level
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    hoops[i].didBallPass = false;
                }

                for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
                {
                    checkpoints[i].didBallPass = false;
                }

                for (int i = live_starting_index; i <= live_ending_index; i++)
                {
                    lives[i].didBallPass = false;
                }

                gameState = 0;
            }
            else if (mx >= 200 && mx <= 315 && my >= 330 && my <= 440 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) // for reseting and playing again
            {
                available_lives = 2;
                available_hoops = hoop_ending_index - hoop_starting_index + 1;
                spawnX = 200, spawnY = 150, ballx = 200, bally = 150;

                //? Reset The Data of the level//flush
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    hoops[i].didBallPass = false;
                }

                for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
                {
                    checkpoints[i].didBallPass = false; // flush
                }

                for (int i = live_starting_index; i <= live_ending_index; i++)
                {
                    lives[i].didBallPass = false;
                }

                gameState = 6;
            }
            else if (mx >= 365 && mx <= 630 && my >= 195 && my <= 275 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            { // for saving the game
                save();
            }
        }

        //! Fail Menu gameState
        if (gameState == 8)
        {
            if (mx >= 370 && mx <= 630 && my >= 150 && my <= 270)
            { // for restarting the game
                available_lives = 2;
                available_hoops = hoop_ending_index - hoop_starting_index + 1;
                spawnX = 200, spawnY = 150, ballx = 200, bally = 150;

                //? Reset The Data of the level
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    hoops[i].didBallPass = false;
                }

                for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
                {
                    checkpoints[i].didBallPass = false;
                }

                for (int i = live_starting_index; i <= live_ending_index; i++)
                {
                    lives[i].didBallPass = false;
                }

                gameState = 6;
            }
            else if (mx >= 200 && mx <= 310 && my >= 150 && my <= 270 && state == GLUT_UP)
            { // for getting to level diagram
                available_lives = 2;
                available_hoops = 0;
                spawnX = 200, spawnY = 150, ballx = 200, bally = 150;

                //? Reset The Data of the level
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    hoops[i].didBallPass = false;
                }

                for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
                {
                    checkpoints[i].didBallPass = false;
                }

                for (int i = live_starting_index; i <= live_ending_index; i++)
                {
                    lives[i].didBallPass = false;
                }
                gameState = 1;
            }
        }
        if (gameState == 9)
        {
            // for pass menu
            // want to go to the level diagram
            if ((mx >= 410 && mx <= 640 && my >= 145 && my <= 275 && state == GLUT_UP) || (mx >= 115 && mx <= 240 && my >= 150 && my <= 270 && state == GLUT_UP))
            {
                available_lives = 2;
                available_hoops = 0;
                spawnX = 200, spawnY = 150, ballx = 200, bally = 150;

                //? Reset The Data of the level
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    hoops[i].didBallPass = false;
                }

                for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
                {
                    checkpoints[i].didBallPass = false;
                }

                for (int i = live_starting_index; i <= live_ending_index; i++)
                {
                    lives[i].didBallPass = false;
                }
                gameState = 1;
                // want to restart the level
            }
            else if ((mx >= 245 && mx <= 365 && my >= 145 && my <= 275) && state == GLUT_UP)
            {
                available_lives = 2;
                available_hoops = hoop_ending_index - hoop_starting_index + 1;
                spawnX = 200, spawnY = 150, ballx = 200, bally = 150;

                //? Reset The Data of the level
                for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
                {
                    hoops[i].didBallPass = false;
                }

                for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
                {
                    checkpoints[i].didBallPass = false;
                }

                for (int i = live_starting_index; i <= live_ending_index; i++)
                {
                    lives[i].didBallPass = false;
                }

                gameState = 6;
            }
            // if (gameState == 11)
            // {
            //     if ((mx >= 200 && mx <= 595 && my >= 50 && my <= 180) && state == GLUT_DOWN)
            //     {
            //         name_taken = true;
            //         strcpy(current_data.name, player_name);
            //         printf("%s\n", current_data.name);
            //         gameState = 1;
            //     }
            //     if (mx >= 520 && mx <= 520 + 240 && my >= 10 && my <=10 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            //     {
            //         gameState = 0;
            //     }
            // }
        }
        if (gameState == 11)
        {
            if ((mx >= 200 && mx <= 595 && my >= 50 && my <= 180) && state == GLUT_DOWN)
            {
                name_taken = true;
                strcpy(current_data.name, player_name);
                printf("%s\n", current_data.name);
                gameState = 1;
            }
            if (mx >= 520 && mx <= 520 + 240 && my >= 10 && my <= 10 + 60 && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
            {
                gameState = 0;
            }
        }

        if (gameState == 10) // continue_menu
        {
            if (mx >= 185 && mx <= 610 && my >= 270 && my <= 350)
            {

                // if(level_1){
                //     goto here_1;
                // }
                // if(level_2){
                //     goto here_2;
                // }
                // if(level_3){
                //     goto here_3;
                // }
                gameState = 1;
            }
            if (mx >= 185 && mx <= 610 && my >= 160 && my <= 240)
            {
                read_write = fopen("read_write.txt", "w");
                fprintf(read_write, "0\n");
                fclose(read_write);
                level_1 = 0;
                level_2 = 0;
                level_3 = 0;
                gameState = 11; // name_taking
            }
            if (mx >= 185 && mx <= 610 && my >= 50 && my <= 130)
            {
                gameState = 0; // exit to main menu
            }
        }

        if (state == GLUT_DOWN)
        {
            printf("camera x: %lf, camera y: %lf \n", cameraX, cameraY);
            printf("x position %d y position %d \n", mx, my); // hey Hasan dont be confused I used it to determine the buttons location to track the gamestate and add comments
        }
    }

    void iMouseWheel(int dir, int mx, int my)
    {
    }

    void iKeyboard(unsigned char key, int state)
    {
        if ((key == 'w' || key == ' ' || key == 'W') && available_jump)
        {
            jump = true;
            v_y_i = V_Y_INITIAL;
        }
        if (gameState == 11 && state == 0)
        {
            ch = key;
            printf("%c\n", ch);
            if (ch == '/' || ch == ' ')
            {
                name_taken = true;
                strcpy(current_data.name, player_name);
                printf("%s\n", current_data.name);
                gameState = 1;
            }
            else if (ch == '\b')
            {
                counter--;
                player_name[counter] = 0;
            }
            else
            {
                player_name[counter] = ch;
                counter++;
            }
        }
    }

    void ballmove()
    {
        if (gameState != 6)
            return;
        del_y = v_y_i * dt - .5 * gravity * dt * dt;
        if (del_y <= -1.5)
            del_y = -1.5; //* Terminal velocity
        bally += del_y;
        v_y_i -= gravity * dt;

        // bally -= gravity;
        if (right)
        {
            ballx += velocity_x;
        }
        if (left)
        {
            ballx -= velocity_x;
        }

        available_jump = false;
        for (int i = platform_starting_index; i <= platform_ending_index; i++)
        {
            double platTop = platforms[i].y + platforms[i].height;
            double platBottom = platforms[i].y;
            double platLeft = platforms[i].x;
            double platRight = platforms[i].x + platforms[i].width;
            double ballBottom = bally - ball_radius;
            double ballTop = bally + ball_radius;
            double ballLeft = ballx - ball_radius;
            double ballRight = ballx + ball_radius;

            // Check for collision
            if (ballRight > platLeft && ballLeft < platRight && ballTop > platBottom && ballBottom < platTop)
            {
                collision = true;

                // Check if ball is landing on top of the platform
                if (ballBottom < platTop && ballBottom > platBottom && ballx > platLeft && ballx < platRight)
                {
                    bally = platTop + ball_radius;
                    // TODO: Implement immediate jump during rebound, currently that's missing
                    v_y_i = 0;
                    del_y = 0;
                    available_jump = true;
                }
                else
                {
                    available_jump = false;
                }

                // Hitting the bottom of the platform
                if (ballTop > platBottom && bally < platBottom)
                {
                    bally = platBottom - ball_radius;
                    v_y_i = 0;
                    lower_side_collision = true;
                }
                else
                {
                    lower_side_collision = false;
                }

                // Hitting the left side of the platform
                if (ballRight > platLeft && ballx < platLeft)
                {
                    ballx = platLeft - ball_radius;
                }

                // Hitting the right side of the platform
                if (ballLeft < platRight && ballx > platRight)
                {
                    ballx = platRight + ball_radius;
                }
            }
        }

        for (int i = trap_starting_index; i <= trap_ending_index; i++)
        {
            double trapLeft = traps[i].x - l / 2;
            double trapRight = traps[i].x + l / 2;
            double trapTop = traps[i].y + l / 2;
            double trapBottom = traps[i].y - l / 2;
            double ballBottom = bally - ball_radius;
            double ballTop = bally + ball_radius;
            double ballLeft = ballx - ball_radius;
            double ballRight = ballx + ball_radius;

            // iShowLoadedImage2(100, 100, &pop_ball, 40, 40);
            // Detect if the ball collides with any of the traps
            if (ballLeft < trapRight && ballRight > trapLeft && ballTop > trapBottom && ballBottom < trapTop)
            {
                if (!didBallPop)
                {
                    available_lives--;
                    didBallPop = true;

                    iPlaySound("assets\\sounds\\balloon-pop-48030.wav", 0, 100);
                }
                break;
            }
        }

        for (int i = hoop_starting_index; i <= hoop_ending_index; i++)
        {
            if (ballx >= hoops[i].x - hoops[i].width / 2 - 3 && ballx <= hoops[i].x + hoops[i].width / 2 + 3)
            {
                if (bally >= hoops[i].y - hoops[i].height / 2 - 3 && bally <= hoops[i].y + hoops[i].height / 2 + 3)
                {
                    if (!hoops[i].didBallPass)
                    {
                        hoops[i].didBallPass = true;
                        available_hoops--;

                        iPlaySound("assets\\sounds\\coin.mp3", 0, 100);
                    }
                }
            }
        }
        if (available_hoops == 0)
        {
            all_hoops_passed = true;
        }

        // TODO: Implement thorn/spike collision
        for (int i = thorn_starting_index; i <= thorn_ending_index; i++)
        {
            double thornLeft = thorns[i].x;
            double thornRight = thorns[i].x + THORN_WIDTH;
            double thornBottom = thorns[i].y;
            double thornTop = thorns[i].y + THORN_HEIGHT;
            double ballBottom = bally - ball_radius;
            double ballTop = bally + ball_radius;
            double ballLeft = ballx - ball_radius;
            double ballRight = ballx + ball_radius;

            if (ballLeft < thornRight && ballRight > thornLeft && ballTop > thornBottom && ballBottom < thornTop)
            {
                if (!didBallPop)
                {
                    available_lives--;
                    didBallPop = true;

                    iPlaySound("assets\\sounds\\balloon-pop-48030.wav", 0, 100);
                }
                break;
                // iDelay(2);
                // ballx = spawnX;
                // bally = spawnY;
            }
        }

        //? Implement life_pickup collision detection.
        for (int i = live_starting_index; i <= live_ending_index; i++)
        {
            double ballBottom = bally - ball_radius;
            double ballTop = bally + ball_radius;
            double ballLeft = ballx - ball_radius;
            double ballRight = ballx + ball_radius;
            double liveLeft = lives[i].x;
            double liveRight = lives[i].x + 40;
            double liveBottom = lives[i].y;
            double liveTop = lives[i].y + 40;

            if (!lives[i].didBallPass && (ballLeft < liveRight && ballRight > liveLeft && ballTop > liveBottom && ballBottom < liveTop))
            {
                available_lives++;
                lives[i].didBallPass = true;

                iPlaySound("assets\\sounds\\coin.mp3", 0, 100);
            }
        }
        //? Implement checkpoint collision detection.
        for (int i = checkpoint_starting_index; i <= checkpoint_ending_index; i++)
        {
            double ballBottom = bally - ball_radius;
            double ballTop = bally + ball_radius;
            double ballLeft = ballx - ball_radius;
            double ballRight = ballx + ball_radius;
            double checkpointLeft = checkpoints[i].x;
            double checkpointRight = checkpoints[i].x + 40;
            double checkpointBottom = checkpoints[i].y;
            double checkpointTop = checkpoints[i].y + 40;

            if (!checkpoints[i].didBallPass && (ballLeft < checkpointRight && ballRight > checkpointLeft && ballTop > checkpointBottom && ballBottom < checkpointTop))
            {
                spawnX = checkpoints[i].x + 20;
                spawnY = checkpoints[i].y + 20;
                checkpoints[i].didBallPass = true;

                iPlaySound("assets\\sounds\\coin.mp3", 0, 100);
            }
        }

        // check for ball open colse shit
        //  check for opening and closing of box
        if (!all_hoops_passed)
        {
            // if (((ballx + 20) >=(box_left_bottom_x))&&())
            // {
            //     ballx = box_left_bottom_x - ball_radius;
            // }
            double platTop = box_left_bottom_y + 100;
            double platBottom = box_left_bottom_y;
            double platLeft = box_left_bottom_x;
            double platRight = box_left_bottom_x + 100;
            double ballBottom = bally - ball_radius;
            double ballTop = bally + ball_radius;
            double ballLeft = ballx - ball_radius;
            double ballRight = ballx + ball_radius;

            if (ballRight > platLeft && ballLeft < platRight && ballTop > platBottom && ballBottom < platTop)
            {
                // collision = true;

                // Check if ball is landing on top of the platform
                if (ballBottom < platTop && ballBottom > platBottom && ballx > platLeft && ballx < platRight)
                {
                    bally = platTop + ball_radius;
                    // TODO: Implement immediate jump during rebound, currently that's missing
                    // v_y_i = 0;
                    // del_y = 0;
                    // available_jump = true;
                }
                else
                {
                    // available_jump = false;
                }

                // Hitting the bottom of the platform
                if (ballTop > platBottom && bally < platBottom)
                {
                    bally = platBottom - ball_radius;
                    // v_y_i = 0;
                    // lower_side_collision = true;
                }
                else
                {
                    // lower_side_collision = false;
                }

                // Hitting the left side of the platform
                if (ballRight > platLeft && ballx < platLeft)
                {
                    ballx = platLeft - ball_radius;
                }

                // Hitting the right side of the platform
                if (ballLeft < platRight && ballx > platRight)
                {
                    ballx = platRight + ball_radius;
                }
            }
        }
        // &&(bally>(box_left_bottom_y-cameraY))&&(bally<(box_left_bottom_y-cameraY+100))
        if ((ballx > (box_left_bottom_x)) && (ballx < (box_left_bottom_x + 100)) && all_hoops_passed)
        {
            level_complete = true;
        }
        if (level_complete)
        {
            gameState = 9;
            time_ending = clock();
            time_diff = (double)((time_ending - time_starting) / CLOCKS_PER_SEC) + level_1_memory_time + level_2_memory_time + level_3_memory_time;
            if (level_playing_now == 1)
            {
                current_data.time_for_level_1 = time_diff;
            }
            else if (level_playing_now == 2)
            {
                current_data.time_for_level_2 = time_diff;
            }
            else if (level_playing_now == 3)
            {
                current_data.time_for_level_3 = time_diff;
            }
            current_data.total_time = current_data.time_for_level_1 + current_data.time_for_level_2 + current_data.time_for_level_3;
            printf("%lf %lf %lf\n", current_data.time_for_level_1, current_data.time_for_level_1, current_data.time_for_level_1);
            read_write = fopen("read_write.txt", "w");
            fprintf(read_write, "0\n");
            fclose(read_write);
            leader_board_save_sort();
        }

        updateCamera();
    }

    void BallPop()
    {
        if (didBallPop)
        {
            iDelay(2);
            if (gameState == 6 && available_lives == 0)
                gameState = 8;
            ballx = spawnX;
            bally = spawnY;
            didBallPop = false;
        }
    }

    void movement()
    {
        if (isKeyPressed('a') || isKeyPressed('A') || isSpecialKeyPressed(GLUT_KEY_LEFT))
        {

            ballx -= velocity_x;
            left = true;
        }
        else
        {
            left = false;
        }
        if (isKeyPressed('d') || isKeyPressed('D') || isSpecialKeyPressed(GLUT_KEY_RIGHT))
        {
            ballx += velocity_x;
            right = true;
        }
        else
        {
            right = false;
        }
    }
    void iSpecialKeyboard(unsigned char key, int state)
    {
        if ((key == GLUT_KEY_UP) && available_jump)
        {
            jump = true;
            v_y_i = V_Y_INITIAL;
        }
    }

    void initialize()
    {
        //    strcpy(current_data.name,"");
        current_data.time_for_level_1 = 999;
        current_data.time_for_level_2 = 999;
        current_data.time_for_level_3 = 20;
        current_data.total_time = current_data.time_for_level_1 + current_data.time_for_level_2 + current_data.time_for_level_3;
    }

    int main(int argc, char *argv[])
    {
        initialize(); // initializes the current data

        // ok so game has started and now we have to copy the text file to our game variables .Lets start with leaderboard
        // copy the leaderboard to our variables

        leaderboardopen = fopen("leaderboard.txt", "r");
        if (!leaderboardopen)
        {
            printf("Cannot read leaderboard file ./n");
            return 1;
        }

        // lets now copy the data from read_write.txt
        for (int i = 0; i < 7; i++)
        {
            fscanf(leaderboardopen, "%s%lf%lf%lf%lf", memory[i].name, &memory[i].time_for_level_1, &memory[i].time_for_level_2, &memory[i].time_for_level_3, &memory[i].total_time);
        }
        for (int i = 0; i < 7; i++)
        {
            printf("%s %lf %lf %lf %lf\n", memory[i].name, memory[i].time_for_level_1, memory[i].time_for_level_2, memory[i].time_for_level_3, memory[i].total_time);
        }

        // read_write=fopen("read_write.txt","r");
        // if (!read_write)
        // {
        //     printf("Cannot read read_write file ./n");
        //     return 1;
        // }
        // fscanf(read_write,"%d",&previous_continue);
        // if(previous_continue){
        //     fscanf(read_write,"%s",current_data.name);
        //     fscanf(read_write,"level_1 %d",&level_1);
        //     fscanf(read_write,"level_2 %d",&level_2);
        //     fscanf(read_write,"level_3 %d",&level_3);
        //     fscanf(read_write,"level_1_time %lf",&current_data.time_for_level_1);
        //     fscanf(read_write,"level_2_time %lf",&current_data.time_for_level_2);
        //     fscanf(read_write,"level_3_time %lf",&current_data.time_for_level_3);
        //     fscanf(read_write,"level_1_memory_time %lf",&level_1_memory_time);
        //     fscanf(read_write,"level_2_memory_time %lf",&level_2_memory_time);
        //     fscanf(read_write,"level_3_memory_time %lf",&level_3_memory_time);
        //     for(int i=0;i<22;i++){
        //         int j;
        //         fscanf(read_write,"hoop %d %d",&j,&hoops[i].didBallPass);
        //     }
        //     for(int i=0;i<5;i++){
        //         int j;
        //         fscanf(read_write,"lives %d %d",&j,&lives[i].didBallPass);
        //     }
        //     for(int i=0;i<8;i++){
        //         int j;
        //         fscanf(read_write,"checkpoint %d %d",&j,&checkpoints[i].didBallPass);
        //     }
        //     fscanf(read_write,"ballX %lf",&ballx);
        //     fscanf(read_write,"ballY %lf",&bally);
        //     fscanf(read_write,"available_lines %d",&available_lives);
        //     fscanf(read_write,"available_hoops %d",&available_hoops);
        //     //scanning complete

        // }
        read_write = fopen("read_write.txt", "r");
        if (!read_write)
        {
            printf("Cannot read read_write file.\n");
            return 1;
        }

        char line[128]; // buffer for each line

        fgets(line, sizeof(line), read_write);
        sscanf(line, "%d", &previous_continue);

        if (previous_continue)
        {
            // read name
            fgets(line, sizeof(line), read_write);
            sscanf(line, "%s", current_data.name);

            // level flags
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_1 %d", &level_1);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_2 %d", &level_2);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_3 %d", &level_3);

            // times
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_1_time %lf", &current_data.time_for_level_1);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_2_time %lf", &current_data.time_for_level_2);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_3_time %lf", &current_data.time_for_level_3);

            // memory times
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_1_memory_time %lf", &level_1_memory_time);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_2_memory_time %lf", &level_2_memory_time);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "level_3_memory_time %lf", &level_3_memory_time);

            // hoops
            for (int i = 0; i < 22; i++)
            {
                int idx, val;
                fgets(line, sizeof(line), read_write);
                sscanf(line, "hoop %d %d", &idx, &val);
                if (idx >= 0 && idx < 22)
                    hoops[idx].didBallPass = val;
            }

            // lives
            for (int i = 0; i < 5; i++)
            {
                int idx, val;
                fgets(line, sizeof(line), read_write);
                sscanf(line, "lives %d %d", &idx, &val);
                if (idx >= 0 && idx < 5)
                    lives[idx].didBallPass = val;
            }

            // checkpoints
            for (int i = 0; i < 8; i++)
            {
                int idx, val;
                fgets(line, sizeof(line), read_write);
                sscanf(line, "checkpoint %d %d", &idx, &val);
                if (idx >= 0 && idx < 8)
                    checkpoints[idx].didBallPass = val;
            }

            // ball position
            fgets(line, sizeof(line), read_write);
            sscanf(line, "ballX %lf", &ballx);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "ballY %lf", &bally);

            // extras
            fgets(line, sizeof(line), read_write);
            sscanf(line, "available_lines %d", &available_lives);
            fgets(line, sizeof(line), read_write);
            sscanf(line, "available_hoops %d", &available_hoops);
        }

        fclose(read_write);

        printf("%d\n", previous_continue);
        printf("current_data.name = %s\n", current_data.name);
        printf("level_1 = %d\n", level_1);
        printf("level_2 = %d\n", level_2);
        printf("level_3 = %d\n", level_3);
        printf("current_data.time_for_level_1 = %lf\n", current_data.time_for_level_1);
        printf("current_data.time_for_level_2 = %lf\n", current_data.time_for_level_2);
        printf("current_data.time_for_level_3 = %lf\n", current_data.time_for_level_3);
        printf("level_1_memory_time = %lf\n", level_1_memory_time);
        printf("level_2_memory_time = %lf\n", level_2_memory_time); // Corrected!
        printf("level_3_memory_time = %lf\n", level_3_memory_time); // Corrected!

        for (int i = 0; i < 22; i++)
        {
            printf("hoop[%d].didBallPass = %d\n", i, hoops[i].didBallPass);
        }

        for (int i = 0; i < 5; i++)
        {
            printf("lives[%d].didBallPass = %d\n", i, lives[i].didBallPass);
        }

        for (int i = 0; i < 8; i++)
        {
            printf("checkpoints[%d].didBallPass = %d\n", i, checkpoints[i].didBallPass);
        }

        printf("ballx = %lf\n", ballx);
        printf("bally = %lf\n", bally);
        printf("available_lives = %d\n", available_lives);
        printf("available_hoops = %d\n", available_hoops);

        fclose(read_write);
        if (iLoadImage(&menuBackground, "assets\\images\\menuBackground.png"))
            printf("Background loaded!\n");
        else
            printf("Failed to load background!\n");

        if (iLoadImage(&logo, "assets\\images\\bounce_classic_transparent.png"))
            printf("Logo loaded!\n");
        else
            printf("Failed to load logo!\n");

        if (iLoadImage(&playButton, "assets\\images\\menu_button_play@4x.png"))
            printf("Success loading playButton!\n");
        else
            printf("Failed loading playButton!\n");

        if (iLoadImage(&leaderboardButton, "assets/images/menu_button_leaderboard@2x.png"))
            printf("Success loading leaderboardButton!\n");
        else
            printf("Failed loading leaderboardButton!\n");

        if (iLoadImage(&creditsButton, "assets\\images\\Credits.jpg"))
            printf("Loaded creditsButton!\n");
        else
            printf("Failed loading creditsButton!\n");

        if (iLoadImage(&instructionsButton, "assets\\images\\instructions.jpg"))
            printf("Loaded instructionsButton!\n");
        else
            printf("Failed to load instructionsButton!\n");

        if (iLoadImage(&exitButton, "assets\\images\\exitButton.jpg"))
            printf("Loaded instructionsButton!\n");
        else
            printf("Failed to load exitButton!\n");

        if (iLoadImage(&ball, "assets\\images\\ball_small@2x.png"))
        {
            iResizeImage(&ball, 40, 40);
            printf("Successfully loaded ballImage!\n");
        }

        else
            printf("Failed loading ballImage!\n");

        if (iLoadImage(&dyn_spike, "assets/images/dyn_thorn@2x.png"))
        {
            iResizeImage(&dyn_spike, 100, 100);
            printf("Successfully loaded trap!\n");
        }

        else
            printf("Failed loading trap!\n");

        if (iLoadImage(&spike, "assets/images/thorn@2x.png"))
            printf("Loaded thorns!\n");
        else
            printf("Couldn't load thorns.\n");

        if (iLoadImage(&pop_ball, "assets\\images\\ball_pop@2x.png"))
        {
            printf("Loaded ballPop!\n");
            iResizeImage(&pop_ball, 40, 40);
        }
        else
        {
            printf("Couldn't load ballPop.\n");
        }
        if (iLoadImage(&level_interface, "assets\\images\\level_interface.png"))
        {
            printf("Loaded Level interface .\n");
            iResizeImage(&level_interface, SCREEN_WIDTH, SCREEN_HEIGHT);
        }
        else
        {
            printf("Failed to load level interface .\n");
        }

        if (iLoadImage(&life, "assets\\images\\life@2x.png"))
        {
            printf("Loaded life icon.\n");
            iResizeImage(&life, 40, 40);
        }
        else
        {
            printf("Failed to load life icon.\n");
        }

        if (iLoadImage(&checkpoint, "assets\\images\\checkpoint@2x.png"))
        {
            printf("Loaded checkpoint icon.\n");
            iResizeImage(&checkpoint, 40, 40);
        }
        else
        {
            printf("Failed to load checkpoint icon.\n");
        }

        if (iLoadImage(&checkpoint_catched, "assets\\images\\checkpoint_catched@2x.png"))
        {
            printf("Loaded checkpoint_catched icon.\n");
            iResizeImage(&checkpoint_catched, 40, 40);
        }
        else
        {
            printf("Failed to load checkpoint_catched icon.\n");
        }

        if (iLoadImage(&pauseMenu, "assets\\images\\pauseMenu.png"))
        {
            printf("Loaded pauseMenu!\n");
            iResizeImage(&pauseMenu, 550, 460);
        }
        else
        {
            printf("Couldn't load pauseMenu.\n");
        }

        if (iLoadImage(&pauseButton, "assets\\images\\pauseButton.png"))
        {
            printf("Loaded pauseButton\n");
            iResizeImage(&pauseButton, 40, 40);
        }
        else
        {
            printf("Couldn't load pauseButton.\n");
        }

        if (iLoadImage(&failMenu, "assets\\images\\failMenu.png"))
        {
            printf("Fail Menu loaded\n");
            iResizeImage(&failMenu, 610, 470);
        }
        else
        {
            printf("FailMenu not loaded.\n");
        }
        if (iLoadImage(&credit_scene, "assets\\images\\Credit Screne.png"))
        {
            printf("Loaded Credit Scene .\n");
            iResizeImage(&credit_scene, 800, 600);
        }
        else
        {
            printf("Failed To Load Credit .\n");
        }

        if (iLoadImage(&instruction_manual, "assets\\images\\instruction_manual.png"))
        {
            printf("Loaded instruction manual .\n\n");
            iResizeImage(&instruction_manual, 800, 600);
        }
        else
        {
            printf("Failed to load instructionn manual .\n");
        }

        if (iLoadImage(&closed_box, "assets\\images\\closed_box.jpg"))
        {
            printf("Loaded closed box image\n");
            iResizeImage(&closed_box, 100, 100);
        }
        else
        {
            printf("Failed to load closed box image.\n");
        }

        if (iLoadImage(&opened_box, "assets\\images\\opened_box.jpg"))
        {
            printf("Loaded opened box image\n");
            iResizeImage(&opened_box, 100, 100);
        }
        else
        {
            printf("Failed to load Opened box image.\n");
        }

        if (iLoadImage(&leader_board, "assets\\images\\leaderboard.PNG"))
        {
            printf("Loaded leader board image\n");
            iResizeImage(&leader_board, 800, 600);
        }
        else
        {
            printf("Failed to load leader board image.\n");
        }

        if (iLoadImage(&previous_game, "assets\\images\\load_previous_game.PNG"))
        {
            printf("Loaded previous game image\n");
            iResizeImage(&previous_game, 800, 600);
        }
        else
        {
            printf("Failed to load previous game image.\n");
        }

        if (iLoadImage(&enter_name, "assets\\images\\name_entering_page.jpg"))
        {
            printf("Loaded name entering image\n");
            iResizeImage(&enter_name, 800, 600);
        }
        else
        {
            printf("Failed to load name entering image.\n");
        }

        if (iLoadImage(&pass_menu, "assets\\images\\passMenu.png"))
        {
            printf("Loaded pass menu image\n");
            iResizeImage(&pass_menu, 550, 460);
        }
        else
        {
            printf("Failed to load pass menu image.\n");
        }

        if (iLoadImage(&saveButton, "assets\\images\\saveButton.png"))
        {
            printf("Loaded pass saveButton image\n");
            iResizeImage(&saveButton, 265, 80);
        }
        else
        {
            printf("Failed to load saveButton image.\n");
        }

        if (iLoadImage(&loadMenu, "assets\\images\\load_previous_game.PNG"))
        {
            printf("Loaded loadMenu image\n");
            iResizeImage(&loadMenu, 800, 600);
        }
        else
        {
            printf("Failed to load loadMenu image.\n");
        }

        channel_1 = iPlaySound("assets\\sounds\\menu_background.mp3", true, 100);

        cloud_annimation_index = iSetTimer(10, animated);
        ballmove_timer_index = iSetTimer(1, ballmove);
        ball_pop_animation_index = iSetTimer(15, BallPop);
        movement_animation_index = iSetTimer(1, movement);
        iOpenWindow(800, 600, "Bounce Classic Lite");
        return 0;
    }
