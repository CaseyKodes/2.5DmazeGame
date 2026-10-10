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

// renders top down version of maze with player in it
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

// when you could move in 4 directions instead of rotating
// this is not called anymore need to reoganize code
void mainLoop(SDL_Renderer* rend, vector<int>& board, int gridSize, int squareLen, int loc) {

    bool running = true;
    SDL_Event event;
    // keep showing window until we decide not to show it anymore
    bool haventWonYet = true; // can be used when we want the user to not be able to play anymore 
    while (running) {
        // Poll for events
        while (SDL_PollEvent(&event)) {
            // Check for the quit event
            if (loc == gridSize * (gridSize - 1) - 2 ){// and haventWonYet) {
                haventWonYet = false;
                cout << "Winning possition";
                //RenderWinning(rend);
            }
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {// and haventWonYet) {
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

// may be redundant not sure if it is needed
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

// this was only for the 2d version, but if we want a mini map it could be cool
// would just need to determine the scalling of the mini map and the player position on it
void drawplayer(SDL_Renderer* rend, float xp, float yp, float dx, float dy) {
    SDL_FRect player = { xp, yp, 10,10 };
    SDL_SetRenderDrawColor(rend, 255, 255, 0, 255);
    SDL_RenderFillRect(rend, &player);

    SDL_SetRenderDrawColor(rend, 255, 0, 255, 255);
    SDL_RenderLine(rend, xp + 5, yp + 5, xp + 5 + dx * 5, yp + 5 + dy * 5);
}

//three 'NOTmain' functions were for old development probably can get rid of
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

int NOT3main(int argc, char* argv[]) {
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

    int n = 4; // any number above 26 does not run; reason unknown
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

// --- Renamed main to 2DmazeGen --- but never called?
static int TwoDMazeGen(int argc, char* argv[]) {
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

    int n = 4; // any number above 26 does not run; reason unknown
    int realWidth = 2 * n + 1;
    makeGrid(n, boxes);

    int playerLocation = realWidth + 1;

    int boxsize = SCREENSIZE / (realWidth + 1); // how big we want the squares to be

    SDL_RenderClear(render);
    renderBoard(render, boxes, realWidth, boxsize, playerLocation + 1, playerLocation);
    SDL_RenderPresent(render);

    mainLoop(render, boxes, realWidth, boxsize, playerLocation);

    return 0;
}

// --- New main function for 2.5D raycasting ---
// this is the true main function it actually doe evrything inside of it
// need to refactor so it functions like a real main function not the whole game
int main(int argc, char* argv[]) {
    int SCREENSIZE = 800;
    int n = 8; // Maze size
    int realWidth = 2 * n + 1;

    SDL_Window* screen = nullptr;
    SDL_Renderer* render = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << SDL_GetError();
        cout << " window error";
        return 1;
    }

    if (!SDL_CreateWindowAndRenderer(
        "2.5D Maze Raycaster", SCREENSIZE, SCREENSIZE, NULL, &screen, &render)) {
        cout << SDL_GetError();
        cout << " window and render error";
        SDL_Quit();
        return 1;
    }

    vector<int> maze;
    makeGrid(n, maze);

    // Find a valid starting position (first open cell)
    double posX = 1.5, posY = 1.5;
    bool found = false;
	double dirX = 1, dirY = 0; // Initial direction
    for (int y = 1; y < realWidth - 1 && !found; ++y) {
        for (int x = 1; x < realWidth - 1; ++x) {
            if (maze[y * realWidth + x] == 0) {
                posX = x + 0.5;
                posY = y + 0.5;
                found = true;
                // --- Determine facing direction ---
                // Check right
                if (maze[y * realWidth + (x + 1)] == 0) {
                    dirX = 1; dirY = 0;
                }
                // Check left
                else if (maze[y * realWidth + (x - 1)] == 0) {
                    dirX = -1; dirY = 0;
                }
                // Check down
                else if (maze[(y + 1) * realWidth + x] == 0) {
                    dirX = 0; dirY = 1;
                }
                // Check up
                else if (maze[(y - 1) * realWidth + x] == 0) {
                    dirX = 0; dirY = -1;
                }
                break;
            }
        }
    }
    // If you want to keep the FOV, set planeX/planeY after dirX/dirY:
    double planeX = dirY * 0.66;
    double planeY = -dirX * 0.66;

    // --- Key state flags ---
    bool moveForward = false, moveBackward = false, turnLeft = false, turnRight = false;

    bool running = true;
    SDL_Event event;

    while (running) {
        // --- Input handling: set/clear key states ---
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.scancode) {
                case SDL_SCANCODE_W: case SDL_SCANCODE_UP:    moveForward = true; break;
                case SDL_SCANCODE_S: case SDL_SCANCODE_DOWN:  moveBackward = true; break;
                case SDL_SCANCODE_A: case SDL_SCANCODE_LEFT:  turnLeft = true; break;
                case SDL_SCANCODE_D: case SDL_SCANCODE_RIGHT: turnRight = true; break;
                }
            }
            if (event.type == SDL_EVENT_KEY_UP) {
                switch (event.key.scancode) {
                case SDL_SCANCODE_W: case SDL_SCANCODE_UP:    moveForward = false; break;
                case SDL_SCANCODE_S: case SDL_SCANCODE_DOWN:  moveBackward = false; break;
                case SDL_SCANCODE_A: case SDL_SCANCODE_LEFT:  turnLeft = false; break;
                case SDL_SCANCODE_D: case SDL_SCANCODE_RIGHT: turnRight = false; break;
                }
            }
        }

        // --- Movement and rotation based on key states ---
        double moveSpeed = 0.04;
        double rotSpeed = 0.05;

        if (moveForward) {
            double nextX = posX + dirX * moveSpeed;
            double nextY = posY + dirY * moveSpeed;
            if (nextX >= 0 && nextX < realWidth && maze[int(posY) * realWidth + int(nextX)] == 0)
                posX = nextX;
            if (nextY >= 0 && nextY < realWidth && maze[int(nextY) * realWidth + int(posX)] == 0)
                posY = nextY;
        }
        if (moveBackward) {
            double nextX = posX - dirX * moveSpeed;
            double nextY = posY - dirY * moveSpeed;
            if (nextX >= 0 && nextX < realWidth && maze[int(posY) * realWidth + int(nextX)] == 0)
                posX = nextX;
            if (nextY >= 0 && nextY < realWidth && maze[int(nextY) * realWidth + int(posX)] == 0)
                posY = nextY;
        }
        if (turnLeft) {
            double oldDirX = dirX;
            dirX = dirX * cos(rotSpeed) - dirY * sin(rotSpeed);
            dirY = oldDirX * sin(rotSpeed) + dirY * cos(rotSpeed);
            double oldPlaneX = planeX;
            planeX = planeX * cos(rotSpeed) - planeY * sin(rotSpeed);
            planeY = oldPlaneX * sin(rotSpeed) + planeY * cos(rotSpeed);
        }
        if (turnRight) {
            double oldDirX = dirX;
            dirX = dirX * cos(-rotSpeed) - dirY * sin(-rotSpeed);
            dirY = oldDirX * sin(-rotSpeed) + dirY * cos(-rotSpeed);
            double oldPlaneX = planeX;
            planeX = planeX * cos(-rotSpeed) - planeY * sin(-rotSpeed);
            planeY = oldPlaneX * sin(-rotSpeed) + planeY * cos(-rotSpeed);
        }

        // --- Raycasting rendering ---
        SDL_SetRenderDrawColor(render, 30, 30, 30, 255);
        SDL_RenderClear(render);

		int columnWidth = 2; // Width of each vertical slice drawn
        for (int x = 0; x < SCREENSIZE; x+=columnWidth) {
            double cameraX = 2 * x / double(SCREENSIZE) - 1;
            double rayDirX = dirX + planeX * cameraX;
            double rayDirY = dirY + planeY * cameraX;

            int mapX = int(posX);
            int mapY = int(posY);

            double sideDistX;
            double sideDistY;

            double deltaDistX = (rayDirX == 0) ? 1e30 : fabs(1 / rayDirX);
            double deltaDistY = (rayDirY == 0) ? 1e30 : fabs(1 / rayDirY);
            double perpWallDist;

            int stepX, stepY;
            int hit = 0;
            int side;

            if (rayDirX < 0) {
                stepX = -1;
                sideDistX = (posX - mapX) * deltaDistX;
            }
            else {
                stepX = 1;
                sideDistX = (mapX + 1.0 - posX) * deltaDistX;
            }
            if (rayDirY < 0) {
                stepY = -1;
                sideDistY = (posY - mapY) * deltaDistY;
            }
            else {
                stepY = 1;
                sideDistY = (mapY + 1.0 - posY) * deltaDistY;
            }

            // Perform DDA
            while (hit == 0) {
                if (sideDistX < sideDistY) {
                    sideDistX += deltaDistX;
                    mapX += stepX;
                    side = 0;
                }
                else {
                    sideDistY += deltaDistY;
                    mapY += stepY;
                    side = 1;
                }
                // Bounds check before accessing maze
                if (mapX < 0 || mapX >= realWidth || mapY < 0 || mapY >= realWidth) {
                    hit = 1; // treat as wall
                }
                else if (maze[mapY * realWidth + mapX] > 0) {
                    hit = 1;
                }
            }

            if (side == 0)
                perpWallDist = (sideDistX - deltaDistX);
            else
                perpWallDist = (sideDistY - deltaDistY);

            int scallingFactor = 3;// scalling this value can make the maze seem more open 
            int lineHeight = (int)(SCREENSIZE / perpWallDist / scallingFactor); 

            int drawStart = -lineHeight / 2 + SCREENSIZE / 2;
            if (drawStart < 0) drawStart = 0;
            int drawEnd = lineHeight / 2 + SCREENSIZE / 2;
            if (drawEnd >= SCREENSIZE) drawEnd = SCREENSIZE - 1;

            // Choose wall color based off of distance from end
            // now wanting wall color to be based off of how close it is to the exit 
            // use radii to determine how far, by that we say each wall has a grid point
            // we will use the smaller number of the 2 coords to determine what color to use
            // those colors will need to be determined how they change at compile time
            // different size maps change the step size
            // still want to vertical or horizontal wall to make slightly different colors
            // need to check which is smaller mapY or mapX
            // realWidth is how many radii there are
            int radii = min(mapY, mapX);
            Uint8 r_init = 255, g_init = 0, b_init = 0;
            Uint8 r_end = 0, g_end = 0, b_end = 255;

            float location_factor = float(radii) / (realWidth / 2.0f); // t in [0, 1]
            if (location_factor > 1.0f) location_factor = 1.0f; // Clamp to 1.0

			Uint8 r_cur, g_cur, b_cur;
			r_cur = r_init + ((r_end - r_init) * location_factor);
			g_cur = g_init + ((g_end - g_init) * location_factor);
			b_cur = b_init + ((b_end - b_init) * location_factor);
            
            // old color choice based off of number in map could be interesting for premade maps
            /*
            int wallType = 1;
            if (mapX >= 0 && mapX < realWidth && mapY >= 0 && mapY < realWidth)
                wallType = maze[mapY * realWidth + mapX];
            Uint8 r = 200, g = 200, b = 200;
            switch (wallType) {
            case 1: r = 200; g = 200; b = 200; break;++-

            case 2: r = 0; g = 255; b = 0; break;
            case 3: r = 255; g = 255; b = 0; break;
            case 4: r = 0; g = 0; b = 255; break;
            case 5: r = 255; g = 0; b = 255; break;
            case 6: r = 255; g = 165; b = 0; break;
            case 7: r = 0; g = 128; b = 128; break;
            case 8: r = 50; g = 205; b = 50; break;
            case 9: r = 255; g = 0; b = 0; break;
            }
            */

			if (side == 1) { r_cur /= 2; g_cur /= 2; b_cur /= 2; } // line use to distringush between vertical and horizontal walls
            SDL_SetRenderDrawColor(render, r_cur, g_cur, b_cur, 255);
            // Draw a filled vertical rectangle instead of a single line
            SDL_FRect column = { (float)x, (float)drawStart, (float)columnWidth, (float)(drawEnd - drawStart) };
            SDL_RenderFillRect(render, &column);
        }

        SDL_RenderPresent(render);
        SDL_Delay(16);
    }

    SDL_Quit();
    return 0;
}