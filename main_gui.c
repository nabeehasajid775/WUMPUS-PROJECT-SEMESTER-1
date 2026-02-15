#include <windows.h>
#include <stdio.h>
#include <mmsystem.h>
#include "game_logic.h"

#define CELL_SIZE 60
#define MARGIN 50

GameState game;
HWND hWndMain;

// Colors
COLORREF COL_BG = RGB(50, 50, 50);
COLORREF COL_GRID_UNKNOWN = RGB(100, 100, 100);
COLORREF COL_GRID_VISITED = RGB(200, 200, 200);
COLORREF COL_PLAYER = RGB(0, 255, 0);       // Green
COLORREF COL_WUMPUS = RGB(255, 0, 0);       // Red
COLORREF COL_PIT = RGB(0, 0, 0);            // Black
COLORREF COL_TREASURE = RGB(255, 215, 0);   // Gold

void DrawGame(HDC hdc) {
    HBRUSH hBrush;
    RECT rect;

    // Draw Background
    GetClientRect(hWndMain, &rect);
    hBrush = CreateSolidBrush(COL_BG);
    FillRect(hdc, &rect, hBrush);
    DeleteObject(hBrush);

    // Draw Grid
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            int left = MARGIN + c * CELL_SIZE;
            int top = MARGIN + r * CELL_SIZE;
            int right = left + CELL_SIZE;
            int bottom = top + CELL_SIZE;
            
            RECT cellRect = {left, top, right, bottom};
            
            // Determine Cell Color
            COLORREF cellColor = COL_GRID_UNKNOWN;
            
            if (r == game.playerRow && c == game.playerCol) {
                 // Even if visited, if player is here, show green (or overlay)
                 cellColor = COL_GRID_VISITED; // We'll draw player on top
            } else if (game.visited[r][c] || game.gameOver != 0) {
                 // Reveal board on Game Over
                if (game.gameOver != 0 || game.visited[r][c]) {
                     cellColor = COL_GRID_VISITED;
                     if (game.grid[r][c] == WUMPUS) cellColor = COL_WUMPUS;
                     else if (game.grid[r][c] == PITS) cellColor = COL_PIT;
                     else if (game.grid[r][c] == TREASURE) cellColor = COL_TREASURE;
                }
            }

            hBrush = CreateSolidBrush(cellColor);
            FillRect(hdc, &cellRect, hBrush);
            DeleteObject(hBrush);
            
            // Draw Borders
            FrameRect(hdc, &cellRect, GetStockObject(BLACK_BRUSH));

             // Draw Player
            if (r == game.playerRow && c == game.playerCol) {
                HBRUSH hPlayerBrush = CreateSolidBrush(COL_PLAYER);
                RECT playerRect = {left + 10, top + 10, right - 10, bottom - 10};
                FillRect(hdc, &playerRect, hPlayerBrush);
                DeleteObject(hPlayerBrush);
            }
             
             // Draw Hints (S/B) if visited and empty
             if (game.visited[r][c] && game.grid[r][c] == EMPTY) {
                  SetBkMode(hdc, TRANSPARENT);
                  char hintText[4] = "";
                  if (game.hint[r][c] == 'S') strcpy(hintText, "S");
                  else if (game.hint[r][c] == 'B') strcpy(hintText, "B");
                  
                  if (game.hint[r][c] != '.') {
                        hintText[0] = game.hint[r][c];
                        hintText[1] = '\0';
                        DrawText(hdc, hintText, -1, &cellRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                  }
             }
        }
    }
    
    // Draw Status Message
    RECT msgRect = {MARGIN, MARGIN + SIZE * CELL_SIZE + 20, MARGIN + SIZE * CELL_SIZE, MARGIN + SIZE * CELL_SIZE + 60};
    SetTextColor(hdc, RGB(255, 255, 255));
    SetBkMode(hdc, TRANSPARENT);
    DrawText(hdc, game.message, -1, &msgRect, DT_LEFT | DT_WORDBREAK);

    if(game.gameOver != 0) {
         RECT restartRect = {MARGIN, MARGIN + SIZE * CELL_SIZE + 70, MARGIN + SIZE * CELL_SIZE, MARGIN + SIZE * CELL_SIZE + 100};
         DrawText(hdc, "Press 'R' to Restart", -1, &restartRect, DT_LEFT);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            DrawGame(hdc);
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_KEYDOWN:
        if (game.gameOver != 0) {
             if (wParam == 'R') {
                  init_game(&game);
                  PlaySound((LPCTSTR)SND_ALIAS_SYSTEMSTART, NULL, SND_ALIAS_ID | SND_ASYNC);
                  InvalidateRect(hWnd, NULL, TRUE);
             }
        } else {
            char dir = 0;
            if (wParam == 'W') dir = 'w';
            if (wParam == 'S') dir = 's';
            if (wParam == 'A') dir = 'a';
            if (wParam == 'D') dir = 'd';
            
            if (dir != 0) {
                int prevR = game.playerRow;
                int prevC = game.playerCol;
                
                move_player(&game, dir);
                InvalidateRect(hWnd, NULL, TRUE);
                
                if (game.gameOver != 0) {
                    if (game.gameOver == 1) { // Win
                         PlaySound((LPCTSTR)SND_ALIAS_SYSTEMEXIT, NULL, SND_ALIAS_ID | SND_ASYNC);
                    } else { // Loss
                         PlaySound((LPCTSTR)SND_ALIAS_SYSTEMHAND, NULL, SND_ALIAS_ID | SND_ASYNC);
                    }
                    MessageBox(hWnd, game.message, "Game Over", MB_OK);
                } else if (prevR == game.playerRow && prevC == game.playerCol) {
                    // Bumped wall (position didn't change)
                    PlaySound((LPCTSTR)SND_ALIAS_SYSTEMHAND, NULL, SND_ALIAS_ID | SND_ASYNC);
                } else {
                    // Normal Move (using a simple beep or default sound as 'footstep')
                   // PlaySound((LPCTSTR)SND_ALIAS_SYSTEMDEFAULT, NULL, SND_ALIAS_ID | SND_ASYNC);
                }
            }
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEX wc;
    HWND hWnd;
    MSG msg;

    init_game(&game);

    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "WompusGUIGame";
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, "Window Registration Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    hWnd = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "WompusGUIGame",
        "Wompus World GUI",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 600,
        NULL, NULL, hInstance, NULL);

    if (hWnd == NULL) {
        MessageBox(NULL, "Window Creation Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    hWndMain = hWnd;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}
