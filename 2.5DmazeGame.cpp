//
// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
// 
// fake3D.cpp : This file contains the 'main' function. Program execution begins and ends there.
// ultimate goal of this project is to make a maze generator using ray tracing 
// 
// site to use to understand raycasting
// https://lodev.org/cgtutor/raycasting.html
// 
// good youtube video with explanation
// https://www.youtube.com/watch?v=gYRrGTC7GtA
// 
// suppose to be the SDL install instructions
// https://www.youtube.com/watch?v=UQhUFhvfzz4
// 
// steps to get there 
// understand how to impliment ray casting
// impliment ray casting 
// make file structure neat 
// complete

#include "generator.h" 

#include <SDL3/SDL.h>

// makes the maze
void makeGrid(int n, vector<int>& board)
{
    GraphList Maze(n);
    makeMap(Maze);

    vector <int> arrayMaze = vector<int>((2 * n - 1) * (2 * n - 1), 1);
    vector <int> boarderMaze = vector<int>((2 * n + 1) * (2 * n + 1), 1);

    fillArray(Maze, arrayMaze);
    addBoarder(arrayMaze, boarderMaze, 2 * n + 1);

    showVector(boarderMaze, n);

    for (int i = 0; i < boarderMaze.size(); i++) {
        board.push_back(boarderMaze[i]);
    }
}

// renders top down version of maze 
bool renderBoard(SDL_Renderer* rend, vector<int>& board, int boardLength, int boxsize, int oldloc, int newloc) {

    // check if the location we want to player to be in is a valid location
    // need to not be a wall and be in the bounds of the grid
    bool toreturn = false;
    if (newloc < board.size() && newloc >= 0 && board[newloc] == 0 && newloc != oldloc) {
        board[newloc] = 9;
        board[oldloc] = 0;
        toreturn = true;
    }

    for (int i = 0; i < board.size(); i++) {
        vector<int> color;
        switch (board[i]) {
        case(0):
            color = { 0,0,0 }; // black
            break;
        case(1):
            color = { 255, 255, 255 }; // white
            break;
        case(2):
            color = { 0, 255, 0 }; // green
            break;
        case(3):
            color = { 255, 255, 0 }; // yellow
            break;
        case(4):
            color = { 0, 0, 255 }; // blue 
            break;
        case(5):
            color = { 255, 0, 255 }; // purple
            break;
        case(6):
            color = { 255, 165, 0 }; // orange 
            break;
        case(7):
            color = { 0, 128, 128 }; // teal 
            break;
        case(8):
            color = { 50, 205, 50 }; // lime greeen
            break;
        case(9):
            color = { 255, 0, 0 }; // red
            break;
        }

        SDL_SetRenderDrawColor(rend, color[0], color[1], color[2], 255);
        int xpos = boxsize * (i % boardLength + 1);
        int ypos = boxsize * (i / boardLength + 1);
        SDL_FRect temp = { xpos, ypos, boxsize, boxsize };
        SDL_RenderFillRect(rend, &temp);

    }
    return toreturn;
}

// still needs work but not important until game can be run in full
void RenderWinning(SDL_Renderer* rend) {
    SDL_SetRenderDrawColor(rend, 255, 0, 255, 255);

    // instead of drawing text what if I draw a crown


    SDL_RenderClear(rend);
    SDL_RenderPresent(rend);
}

// when you could move in 4 directions instead of rotating
void mainLoop(SDL_Renderer* rend, vector<int>& board, int gridSize, int squareLen, int loc) {

    bool running = true;
    SDL_Event event;
    // keep showing window until we decide not to show it anymore
    bool haventWonYet = true;
    while (running) {
        // Poll for events
        while (SDL_PollEvent(&event)) {
            // Check for the quit event
            if (loc == gridSize * (gridSize - 1) - 2 and haventWonYet) {
                haventWonYet = false;
                cout << "Winning possition";
                RenderWinning(rend);
            }
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN and haventWonYet) {
                bool newLittle = false; // a flag to make sure only the keys we wnat to be pressed create a new frame
                int newLocation = loc;
                switch (event.key.scancode) {
                case (SDL_SCANCODE_W):
                case (SDL_SCANCODE_UP):
                    cout << " W ";
                    newLocation -= (gridSize);
                    newLittle = true;
                    break;
                case (SDL_SCANCODE_A):
                case (SDL_SCANCODE_LEFT):
                    cout << " A ";
                    newLocation -= 1;
                    newLittle = true;
                    break;
                case (SDL_SCANCODE_S):
                case (SDL_SCANCODE_DOWN):
                    cout << " S ";
                    newLocation += (gridSize);
                    newLittle = true;
                    break;
                case (SDL_SCANCODE_D):
                case (SDL_SCANCODE_RIGHT):
                    cout << " D ";
                    newLocation += 1;
                    newLittle = true;
                    break;
                }
                bool swap = false;
                if (newLittle) {
                    SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
                    SDL_RenderClear(rend);
                    swap = renderBoard(rend, board, gridSize, squareLen, loc, newLocation);
                    SDL_RenderPresent(rend);
                }
                if (swap) {
                    loc = newLocation;
                }
            }
        }
    }
}

void drawboard(SDL_Renderer* rend, vector<int> board, int boardlen, float boxSize) {

    for (int i = 0; i < board.size(); i++) {
        vector<int> color;
        switch (board[i]) {
        case(0):
            color = { 0,0,0 }; // black
            break;
        case(1):
            color = { 255, 255, 255 }; // white
            break;
        case(2):
            color = { 0, 255, 0 }; // green
            break;
        case(3):
            color = { 255, 255, 0 }; // yellow
            break;
        case(4):
            color = { 0, 0, 255 }; // blue 
            break;
        case(5):
            color = { 255, 0, 255 }; // purple
            break;
        case(6):
            color = { 255, 165, 0 }; // orange 
            break;
        case(7):
            color = { 0, 128, 128 }; // teal 
            break;
        case(8):
            color = { 144, 213, 255 }; // light blue
            break;
        case(9):
            color = { 255, 0, 0 }; // red
            break;
        }

        SDL_SetRenderDrawColor(rend, color[0], color[1], color[2], 255);
        int xpos = boxSize * (i % boardlen + 1);
        int ypos = boxSize * (i / boardlen + 1);
        SDL_FRect temp = { xpos, ypos, boxSize, boxSize };
        SDL_RenderFillRect(rend, &temp);
    }
}

void drawplayer(SDL_Renderer* rend, float xp, float yp, float dx, float dy) {
    SDL_FRect player = { xp, yp, 10,10 };
    SDL_SetRenderDrawColor(rend, 255, 255, 0, 255);
    SDL_RenderFillRect(rend, &player);

    SDL_SetRenderDrawColor(rend, 255, 0, 255, 255);
    SDL_RenderLine(rend, xp + 5, yp + 5, xp + 5 + dx * 5, yp + 5 + dy * 5);
}

int main(int argc, char* argv[]) {
    int SCREENSIZE = 500;

    SDL_Window* screen = nullptr;
    SDL_Renderer* render = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << SDL_GetError();
        cout << " window error";
        return 1;
    }

    // make window
    if (!SDL_CreateWindowAndRenderer(
        "Maze Game", SCREENSIZE, SCREENSIZE, NULL, &screen, &render)) {
        cout << SDL_GetError();
        cout << " window and render error";
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
    SDL_RenderClear(render);

    vector<int> boxes;

    int n = 7; // any number above 26 does not run; reason unknown
    int realWidth = 2 * n + 1;
    makeGrid(n, boxes);
    //showVector(boxes, n); // showing original board

    int playerLocation = realWidth + 1;

    int boxsize = SCREENSIZE / (realWidth + 1); // how big we want the squares to be

    SDL_RenderClear(render);
    renderBoard(render, boxes, realWidth, boxsize, playerLocation + 1, playerLocation);
    SDL_RenderPresent(render);

    mainLoop(render, boxes, realWidth, boxsize, playerLocation);

    return 0;
}

int NOTmain(int argc, char* argv[]) {
    //define screen size and grid block size
    int SCREENSIZE = 500;
    int gridSpaces = 12;
    int trueWidth = 2 * gridSpaces + 1;
    int gridSize = SCREENSIZE / (trueWidth + 1);

    // init starting pos to be the top left corner
    double xpos = gridSize / 2, ypos = gridSize / 2;
    // init staring dir to be looking right
    double xdir = 1, ydir = 0;

    // plane vector or camera vector
    double xplane = 0, yplane = .66;

    // time values for cur and prev frames
    double time = 0, oldtime = 0;

    SDL_Window* screen = nullptr;
    SDL_Renderer* render = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << SDL_GetError();
        cout << " window error";
        return 1;
    }

    // make window
    if (!SDL_CreateWindowAndRenderer(
        "Maze Game", SCREENSIZE, SCREENSIZE, NULL, &screen, &render)) {
        cout << SDL_GetError();
        cout << " window and render error";
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
    SDL_RenderClear(render);

    vector<int> boxes;

    int n = 10; // any number above 26 does not run; reason unknown
    int realWidth = 2 * n + 1;
    makeGrid(n, boxes);
    //showVector(boxes, n); // showing original board

    // at this point we have the maze generated 
    //need to display it



    return 0;
}

int NOT2main(int argc, char* argv[]) {

    // testing ray casting 

    vector<int> setBoard = {
        1,1,1,1,1,1,1,1,1,1,1,1,
        1,0,0,2,0,0,0,0,0,6,0,1,
        1,0,0,2,0,0,0,0,0,6,0,1,
        1,0,0,2,0,0,0,0,0,6,0,1,
        1,0,0,0,0,0,0,0,0,7,0,1,
        1,9,9,0,0,3,3,0,0,7,0,1,
        1,0,0,0,0,3,3,0,0,0,0,1,
        1,0,0,0,0,0,0,0,0,5,0,1,
        1,8,8,0,0,0,0,0,0,5,5,1,
        1,0,0,0,0,0,0,0,0,0,0,1,
        1,0,0,0,0,4,4,4,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,1,1,
    };

    int SCREENSIZE = 750;

    SDL_Window* screen = nullptr;
    SDL_Renderer* render = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << SDL_GetError();
        cout << " window error";
        return 1;
    }

    // make window
    if (!SDL_CreateWindowAndRenderer(
        "Raycast Test", SCREENSIZE, SCREENSIZE, NULL, &screen, &render)) {
        cout << SDL_GetError();
        cout << " window and render error";
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
    SDL_RenderClear(render);

    /*

    we hold and x, y, and angle for the 'player'
    when the player moves back or forward we change x and y according to the angle x
    and when the player turns left or right we change the angle

    we DO NOT actually store the player on the baord, by only holding their position we
    are able to use their position to calculate what their view should look like

    int mainloop we need to
        take keybaord inputs ange adjust xpos ypos and angle
        redarw the view

    */


    float xpos = 70.0;
    float ypos = 30.0;

    float angle = 0.0;

    float derivativeX = cos(angle) * 5;
    float derivativeY = sin(angle) * 5;


    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            // getting key board inputs
            if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.scancode) {
                case (SDL_SCANCODE_W):
                case (SDL_SCANCODE_UP):
                    //cout << " forward ";
                    xpos += derivativeX;
                    ypos += derivativeY;
                    break;
                case (SDL_SCANCODE_S):
                case (SDL_SCANCODE_DOWN):
                    //cout << " backward ";
                    xpos -= derivativeX;
                    ypos -= derivativeY;
                    break;
                case (SDL_SCANCODE_D):
                case (SDL_SCANCODE_RIGHT):
                    //cout << " turn right ";
                    angle += 0.1;
                    if (angle > 2 * 3.1415)
                        angle -= 2 * 3.1415;
                    derivativeX = cos(angle) * 5;
                    derivativeY = sin(angle) * 5;
                    break;
                case (SDL_SCANCODE_A):
                case (SDL_SCANCODE_LEFT):
                    //cout << " turn left ";
                    angle -= 0.1;
                    if (angle < 0)
                        angle += 2 * 3.1415;
                    derivativeX = cos(angle) * 5;
                    derivativeY = sin(angle) * 5;
                    break;
                }
            }

            SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
            SDL_RenderClear(render);

            int screenLen = sqrt(setBoard.size());

            drawboard(render, setBoard, screenLen, SCREENSIZE / screenLen); // this is the baord it should never change

            drawplayer(render, xpos, ypos, derivativeX, derivativeY); // player should only be able to move through spaces on the board that

            SDL_RenderPresent(render);
        }
    }

    return 0;
}
