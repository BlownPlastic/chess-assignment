#include <iostream>
#include <iomanip>
#include <cmath>    // For abs()
#include <vector>   // Dynamic array
#include <string>   // char array is too hard to use
#include <raylib.h> // For raylib library that contains external functions with explanations below
#include <fstream>  // For file handling
using namespace std;

// Structures declaration
struct PIECE
{
    int type = 0;  // 0 = Empty, 1 = Pawn, 2 = Knight, 3 = Bishop, 4 = Rook, 5 = Queen, 6 = King
    int color = 0; // 0 = None, 1 = White, 2 = Black
};

struct MOVE
{
    int startRow = 0, startCol = 0; // 0 = Empty
    int endRow = 0, endCol = 0;
    PIECE pieceMoved;
    PIECE pieceCaptured;
};

// Vectors declaration
vector<vector<PIECE>> board(8, vector<PIECE>(8));
// To declare 2D array we use "datatype name[rows][columns]"
// To declare 2D vector we use "vector<vector<datatype>> name(rows, vector<datatype>(columns))"
vector<MOVE> moveHistory;

// Function declarations
void setupBoard(void);                                                // Setup inital position of chess pieces and store into 2D vector
void handleInput(void);                                               // Handle current input and current turn
void drawBoard(void);                                                 // Draw the 8x8 chessboard
bool isValidMove(int startRow, int startCol, int endRow, int endCol); // Determine if the move is valid
bool isPathClear(int startRow, int startCol, int endRow, int endCol); // Determine if the path betweeen destination and initial tile is clear
bool isKingInCheck(int color);                                        // Determine if the king is in check
bool isCheckmate(int color);                                          // Determine if king is in checkmate

// ---------- NEW: functions for the resign/draw menu ----------
bool handleMenuInput(void);         // Handles clicks on the Menu button and the 3 option buttons. Returns true if it handled the click.
void drawMenu(void);                // Draws the bottom bar, the Menu button, and the popup with the 3 options
void endGame(string resultMessage); // Ends the game and stores the message to display
// ----------------------------------------------------------------

// ---------- NEW: functions for pawn promotion ----------
void promotePawn(int row, int col, int pieceType); // Promotes the pawn at (row, col) to the chosen piece type
bool handlePromotionInput(void);                   // Handles clicks on the 4 promotion option buttons. Returns true if it handled the click.
void drawPromotionMenu(void);                      // Draws the popup with the 4 promotion options
void finishTurn(void);                             // Switches currentTurn and checks for checkmate (shared by normal moves and promotions)
// ----------------------------------------------------------------

// Global variables
int selectedRow = -1;
int selectedCol = -1;
int currentTurn = 1; // 1 = White, 2 = Black

// ---------- NEW: variables for the resign/draw menu ----------
const int BOARD_SIZE = 800; // the chess board itself stays 800x800
const int BAR_HEIGHT = 60;  // extra strip at the bottom for the Menu button
const int WINDOW_HEIGHT = BOARD_SIZE + BAR_HEIGHT;

bool showMenu = false;      // true = the 3 option buttons are visible
bool gameOver = false;      // true = game has ended (resign or draw or checkmate)
string gameResultText = ""; // message shown when the game ends

Rectangle menuButton = {650, 810, 130, 40}; // the "Menu" button in the bottom bar
Rectangle resignWhiteBtn = {250, 320, 300, 60};
Rectangle resignBlackBtn = {250, 400, 300, 60};
Rectangle drawBtn = {250, 480, 300, 60};
// ----------------------------------------------------------------

// ---------- NEW: variables for pawn promotion ----------
bool showPromotionMenu = false; // true = the piece selection popup is visible
int promotionRow = -1;          // row of the pawn waiting to be promoted
int promotionCol = -1;          // column of the pawn waiting to be promoted
int promotionColor = 0;         // color of the pawn waiting to be promoted (1 = White, 2 = Black)

Rectangle promoteQueenBtn = {250, 260, 300, 60};
Rectangle promoteRookBtn = {250, 340, 300, 60};
Rectangle promoteBishopBtn = {250, 420, 300, 60};
Rectangle promoteKnightBtn = {250, 500, 300, 60};
// ----------------------------------------------------------------

// Main function
int main(void)
{
    // Initialize window and OpenGL context
    InitWindow(800, WINDOW_HEIGHT, "Console-Based Chess Game System"); // void InitWindow(int width, int height, const char *title); // NEW: was 800, now taller for the bottom bar

    setupBoard();

    // WindowShouldClose() checks if application should close (ESC key pressed or windows close icon clicked)
    while (!WindowShouldClose()) // while loop checks if the application is still opening
    {
        handleInput();

        BeginDrawing(); // Setup canvas to start drawing

        ClearBackground(WHITE); // Set background color

        drawBoard();

        EndDrawing(); // End canvas drawing
    }

    CloseWindow(); // Close window and unload OpenGL context

    return 0;
}

// Setup inital position of chess pieces and store into 2D vector
void setupBoard(void)
{
    // Black Rook 1 & 2
    board[0][0].type = 4;  // 4 = Rook
    board[0][0].color = 2; // 2 = Black
    board[0][7].type = 4;
    board[0][7].color = 2;

    // Black Knight 1 & 2
    board[0][1].type = 2;  // 2 = Knight
    board[0][1].color = 2; // 2 = Black
    board[0][6].type = 2;
    board[0][6].color = 2;

    // Black Bishop 1 & 2
    board[0][2].type = 3;  // 3 = Bishop
    board[0][2].color = 2; // 2 = Black
    board[0][5].type = 3;
    board[0][5].color = 2;

    // Black Queen
    board[0][3].type = 5;  // 5 = Queen
    board[0][3].color = 2; // 2 = Black

    // Black King
    board[0][4].type = 6;  // 6 = King
    board[0][4].color = 2; // 2 = Black

    // Black Pawns
    for (int i = 0; i < 8; i++)
    {
        board[1][i].type = 1;  // 1 = Pawn
        board[1][i].color = 2; // 2 = White
    }

    // White Rook 1 & 2
    board[7][0].type = 4;  // 4 = Rook
    board[7][0].color = 1; // 1 = White
    board[7][7].type = 4;
    board[7][7].color = 1;

    // White Knight 1 & 2
    board[7][1].type = 2;  // 2 = Knight
    board[7][1].color = 1; // 1 = White
    board[7][6].type = 2;
    board[7][6].color = 1;

    // White Bishop 1 & 2
    board[7][2].type = 3;  // 3 = Bishop
    board[7][2].color = 1; // 1 = White
    board[7][5].type = 3;
    board[7][5].color = 1;

    // White Queen
    board[7][3].type = 5;  // 5 = Queen
    board[7][3].color = 1; // 1 = White

    // White King
    board[7][4].type = 6;  // 6 = King
    board[7][4].color = 1; // 1 = White

    // White Pawns
    for (int i = 0; i < 8; i++)
    {
        board[6][i].type = 1;  // 1 = Pawn
        board[6][i].color = 1; // 1 = White
    }
}

// Function definitions
// Handle current input and current turn
void handleInput(void)
{
    // Check if left mouse button has been pressed, if yes then get the row and column of clicked grid
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (handlePromotionInput())
            return; // NEW: if a promotion popup is open, this click chooses the piece (or is ignored) and stops here

        if (handleMenuInput())
            return; // NEW: if the click was on the Menu button or one of the 3 options, stop here

        int clickedCol = GetMouseX() / 100; // GetMouseX() gets the x-pos of mouse cursor
        int clickedRow = GetMouseY() / 100; // GetMouseY() gets the y-pos of mouse cursor
                                            // cout << "Clicked: Row " << clickedRow << ", Col " << clickedCol << endl;
        if (clickedRow > 7 || gameOver)
            return; // NEW: ignore clicks in the bottom bar, and ignore all clicks once the game has ended

        // Move pieces
        if (selectedRow == -1) // If nothing is selected
        {
            // Select piece if tile is not empty and if color of the pieces match current turn
            if (board[clickedRow][clickedCol].type != 0 && board[clickedRow][clickedCol].color == currentTurn)
            {
                selectedRow = clickedRow;
                selectedCol = clickedCol;
            }
        }
        else // If a piece is selected
        {
            if (isValidMove(selectedRow, selectedCol, clickedRow, clickedCol)) // If the move is valid
            {
                // Temporarily make the move (to detect if king is in check)
                PIECE tempMoved = board[selectedRow][selectedCol];
                PIECE tempCaptured = board[clickedRow][clickedCol];

                // Move piece to new square
                board[clickedRow][clickedCol] = tempMoved;

                // Clear the original square
                board[selectedRow][selectedCol].type = 0;
                board[selectedRow][selectedCol].color = 0;

                if (isKingInCheck(currentTurn))
                {
                    // Undo simulation if king is in check
                    board[selectedRow][selectedCol] = tempMoved;
                    board[clickedRow][clickedCol] = tempCaptured;
                }
                else // Safe move
                {
                    // Record the move history before changing the board
                    MOVE currentMove;
                    currentMove.startRow = selectedRow;
                    currentMove.startCol = selectedCol;
                    currentMove.endRow = clickedRow;
                    currentMove.endCol = clickedCol;
                    currentMove.pieceMoved = board[selectedRow][selectedCol];
                    currentMove.pieceCaptured = board[clickedRow][clickedCol];
                    moveHistory.push_back(currentMove); // push_back() is a function that append elements to the back of the vector

                    // ---------- NEW: pawn promotion ----------
                    // If a pawn just reached the last rank, pause here and let the
                    // player pick what to promote it to instead of ending the turn.
                    if (board[clickedRow][clickedCol].type == 1 && (clickedRow == 0 || clickedRow == 7))
                    {
                        showPromotionMenu = true;
                        promotionRow = clickedRow;
                        promotionCol = clickedCol;
                        promotionColor = board[clickedRow][clickedCol].color;
                    }
                    else
                    {
                        finishTurn(); // No promotion needed, so switch turns / check checkmate right away
                    }
                    // ----------------------------------------------------------------
                }
            }

            // Reset selection
            selectedRow = -1;
            selectedCol = -1;
        }
    }
}

// Draw the 8x8 chessboard
void drawBoard(void)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            Color squareColor;        // Color structure is already defined in raylib library
            if ((row + col) % 2 == 0) // Creates alternating chessboard pattern
                squareColor = LIGHTGRAY;
            else
                squareColor = DARKGRAY;

            // Draw a color-filled rectangle (square)
            DrawRectangle(col * 100, row * 100, 100, 100, squareColor); // void DrawRectangle(int posX, int posY, int width, int height, Color color);

            // Highlight selected piece
            if (row == selectedRow && col == selectedCol)
            {
                DrawRectangle(col * 100, row * 100, 100, 100, GREEN);
            }

            // If not empty, draw image of pieces into chessboard
            if (board[row][col].type != 0)
            {
                const char *pieceChar = "";   // raylib DrawText() requires const char* parameter
                switch (board[row][col].type) // Determine the chess pieces
                {
                case 1:
                    pieceChar = "P"; // 1 = Pawn
                    break;
                case 2:
                    pieceChar = "N"; // 2 = Knight, N for Knight (K is already for King)
                    break;
                case 3:
                    pieceChar = "B"; // 3 = Bishop
                    break;
                case 4:
                    pieceChar = "R"; // 4 = Rook
                    break;
                case 5:
                    pieceChar = "Q"; // 5 = Queen
                    break;
                case 6:
                    pieceChar = "K"; // 6 = King
                    break;
                }

                Color textColor;
                if (board[row][col].color == 1) // Determine the colour of the pieces
                    textColor = RAYWHITE;       // 1 = White
                else
                    textColor = BLACK; // 2 = Black

                DrawText(pieceChar, col * 100 + 35, row * 100 + 25, 50, textColor); // NEEDS TO BE CHANGED INTO PICS
            }
        }
    }

    drawMenu(); // NEW: draws the bottom bar, Menu button, and the 3-option popup if open

    drawPromotionMenu(); // NEW: draws the pawn promotion popup if a promotion is pending
}

// Determine if the move is valid
bool isValidMove(int startRow, int startCol, int endRow, int endCol)
{
    // Prevent capturing your own piece
    if (board[endRow][endCol].type != 0 && board[endRow][endCol].color == currentTurn) // if destination tile is not empty AND the tile has own piece
    {
        return false;
    }

    int pieceType = board[startRow][startCol].type;
    int rowDiff = abs(endRow - startRow); // Calculate the difference of row
    int colDiff = abs(endCol - startCol); // Calculate the difference of columns

    // Determine the valid moves for various chess pieces
    switch (pieceType) // break; is not needed in the following case because the function instantly return a bool value
    {
    case 1: // 1 = Pawn
    {
        int direction; // White moves up (-1), Black moves down (+1)
        if (currentTurn == 1)
            direction = -1;
        else
            direction = 1;

        int startMoveRow; // Determine the starting row of the game
        if (currentTurn == 1)
            startMoveRow = 6;
        else
            startMoveRow = 1;

        // Move 1 square forward
        if (colDiff == 0 && (endRow == startRow + direction) && board[endRow][endCol].type == 0) // if column difference = 0 AND destination row = initial row +(-) 1 AND if the destination tile is empty
            return true;

        // Move 2 squares forward (first move)
        else if (colDiff == 0 && startRow == startMoveRow && (endRow == startRow + 2 * direction) && board[endRow][endCol].type == 0 && board[startRow + direction][startCol].type == 0)
            // if column diff = 0 AND initial row = its very intial row (1 or 6) AND destination row = initial row +(-) 2 AND the destination tile is empty
            return true;

        // Capture diagonally
        else if (colDiff == 1 && endRow == startRow + direction && board[endRow][endCol].type != 0) // if column difference = 0 AND destination row = initial row +(-) 1 AND the destination file is not your own piece
            return true;

        else
            return false;
    }

    case 2:                                                                   // 2 = Knight
        if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)) // Moves in L-shaped with no restrictions
            return true;
        else
            return false;

    case 3:                                                                        // 3 = Bishop
        if (rowDiff == colDiff && isPathClear(startRow, startCol, endRow, endCol)) // Moves diagonally
            return true;
        else
            return false;

    case 4:                                                                                    // 4 = Rook
        if ((rowDiff == 0 || colDiff == 0) && isPathClear(startRow, startCol, endRow, endCol)) // Moves in a straight line
            return true;
        else
            return false;

    case 5:                                                                                                          // 5 = Queen
        if ((rowDiff == 0 || colDiff == 0 || rowDiff == colDiff) && isPathClear(startRow, startCol, endRow, endCol)) // Moves in a straight line or diagonally
            return true;
        else
            return false;

    case 6:                               // 6 = King
        if (rowDiff <= 1 && colDiff <= 1) // Moves 1 block to surrounding tiles
            return true;
        else
            return false;
    }

    return false; // If any of the moves condition does not meet any of the above, return false
}

// Determine if the path betweeen destination and initial tile is clear
bool isPathClear(int startRow, int startCol, int endRow, int endCol)
{
    int rowDir = 0; // Row direction
    int colDir = 0; // Column direction

    if (endRow > startRow) // if destination row > initial row
        rowDir = 1;
    else if (endRow < startRow) // if destination row < initial row
        rowDir = -1;

    if (endCol > startCol) // if destination column > initial column
        colDir = 1;
    else if (endCol < startCol) // if destination column < initial column
        colDir = -1;

    // Temporary variables for checking
    int r = startRow + rowDir;
    int c = startCol + colDir;

    // Check squares between start and end
    while (r != endRow || c != endCol) // Checks if the path moved by the piece is empty one by one
    {
        if (board[r][c].type != 0) // if tile is not empty, return false (path between initial and destination tile is not empty)
            return false;

        r += rowDir;
        c += colDir;
    }

    return true; // If reached enemy tile while the path is clear, return true
}

// Determine if the king is in check
bool isKingInCheck(int color)
{
    int kingRow = -1, kingCol = -1;

    // Find the king's position
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (board[r][c].type == 6 && board[r][c].color == color)
            {
                kingRow = r;
                kingCol = c;
            }
        }
    }

    int enemyColor; // Determine enemy color, 1 = White, 2 = Black
    if (color == 1)
        enemyColor = 2;
    else
        enemyColor = 1;

    int originalTurn = currentTurn;
    currentTurn = enemyColor; // Temporarily swap turn to use isValidMove() for enemy pieces

    // Check if any enemy piece can attack the king
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (board[r][c].color == enemyColor)
            {
                if (isValidMove(r, c, kingRow, kingCol))
                {
                    currentTurn = originalTurn; // Swap back to original turn
                    return true;
                }
            }
        }
    }

    currentTurn = originalTurn; // Swap back to original turn

    return false;
}

// Determine if a king is in checkmate
bool isCheckmate(int color)
{
    if (!isKingInCheck(color)) // if king is not in check, return false
        return false;

    // Test every possible move for all the current move pieces
    for (int startR = 0; startR < 8; startR++)
    {
        for (int startC = 0; startC < 8; startC++)
        {
            if (board[startR][startC].color == color)
            {
                for (int endR = 0; endR < 8; endR++)
                {
                    for (int endC = 0; endC < 8; endC++)
                    {
                        if (isValidMove(startR, startC, endR, endC))
                        {
                            // Simulate move
                            PIECE tempMoved = board[startR][startC];
                            PIECE tempCaptured = board[endR][endC];

                            board[endR][endC] = tempMoved;
                            board[startR][startC].type = 0;
                            board[startR][startC].color = 0;

                            bool stillInCheck = isKingInCheck(color); // true if king is in check

                            // Undo simulation
                            board[startR][startC] = tempMoved;
                            board[endR][endC] = tempCaptured;

                            // If at least one move gets out of check (stillInCheck = false), it is not checkmate (return false)
                            if (!stillInCheck)
                                return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

// ---------- NEW: functions for the resign/draw menu ----------

// Ends the game and stores the message that will be shown in the bottom bar
void endGame(string resultMessage)
{
    gameOver = true;
    showMenu = false;
    gameResultText = resultMessage;
    cout << resultMessage << endl;
}

// Checks clicks against the Menu button and the 3 option buttons.
// Returns true if it handled the click (so the caller should not also try to move a piece).
bool handleMenuInput(void)
{
    Vector2 mousePos = GetMousePosition();

    if (!gameOver && CheckCollisionPointRec(mousePos, menuButton))
    {
        showMenu = !showMenu; // toggle the menu open/closed
        return true;
    }

    if (showMenu)
    {
        if (CheckCollisionPointRec(mousePos, resignWhiteBtn))
        {
            endGame("White resigns. Black wins!");
            return true;
        }
        else if (CheckCollisionPointRec(mousePos, resignBlackBtn))
        {
            endGame("Black resigns. White wins!");
            return true;
        }
        else if (CheckCollisionPointRec(mousePos, drawBtn))
        {
            endGame("Game drawn by agreement.");
            return true;
        }

        // Menu is open but the click was somewhere else (e.g. the board) -> still "consume" it
        // so the player can't sneak in a move while the menu is open.
        return true;
    }

    return false; // click was not related to the menu at all
}

// Draws the bottom bar, the Menu button, and the popup with the 3 options
void drawMenu(void)
{
    // Bottom bar background
    DrawRectangle(0, BOARD_SIZE, BOARD_SIZE, BAR_HEIGHT, RAYWHITE);

    // Menu button
    DrawRectangleRec(menuButton, gameOver ? GRAY : SKYBLUE);
    DrawRectangleLinesEx(menuButton, 2, BLACK);
    DrawText("Menu", menuButton.x + 35, menuButton.y + 10, 20, BLACK);

    // Status text: whose turn it is, or the game result
    if (gameOver)
        DrawText(gameResultText.c_str(), 20, 820, 20, RED);
    else
        DrawText(currentTurn == 1 ? "White's turn" : "Black's turn", 20, 820, 20, BLACK);

    // The 3-option popup, drawn on top of the board when open
    if (showMenu)
    {
        DrawRectangle(0, 0, BOARD_SIZE, BOARD_SIZE, Fade(BLACK, 0.6f)); // dim the board

        DrawRectangle(200, 260, 400, 320, RAYWHITE);
        DrawRectangleLines(200, 260, 400, 320, BLACK);
        DrawText("Game Options", 280, 280, 24, BLACK);

        DrawRectangleRec(resignWhiteBtn, LIGHTGRAY);
        DrawRectangleLinesEx(resignWhiteBtn, 2, BLACK);
        DrawText("White Resigns", resignWhiteBtn.x + 60, resignWhiteBtn.y + 18, 20, BLACK);

        DrawRectangleRec(resignBlackBtn, LIGHTGRAY);
        DrawRectangleLinesEx(resignBlackBtn, 2, BLACK);
        DrawText("Black Resigns", resignBlackBtn.x + 60, resignBlackBtn.y + 18, 20, BLACK);

        DrawRectangleRec(drawBtn, LIGHTGRAY);
        DrawRectangleLinesEx(drawBtn, 2, BLACK);
        DrawText("Draw", drawBtn.x + 130, drawBtn.y + 18, 20, BLACK);
    }
}
// ----------------------------------------------------------------

// ---------- NEW: functions for pawn promotion ----------

// Switches currentTurn and checks for checkmate. This used to be inline in handleInput(),
// but is now its own function so both a normal move AND a finished promotion can call it.
void finishTurn(void)
{
    // Update current turn
    if (currentTurn == 1)
        currentTurn = 2;
    else
        currentTurn = 1;

    // Announce checkmate
    if (isCheckmate(currentTurn))
    {
        if (currentTurn == 1) // Because currentTurn already changed in last step
            currentTurn = 2;
        else
            currentTurn = 1;

        cout << "Checkmate! Player " << currentTurn << " wins!" << endl;
        endGame("Checkmate! Player " + to_string(currentTurn) + " wins!");
    }
}

// Promotes the pawn at (row, col) to the chosen piece type (2 = Knight, 3 = Bishop, 4 = Rook, 5 = Queen)
void promotePawn(int row, int col, int pieceType)
{
    board[row][col].type = pieceType;

    // Close the promotion popup
    showPromotionMenu = false;
    promotionRow = -1;
    promotionCol = -1;
    promotionColor = 0;

    finishTurn(); // Now that the pawn has been promoted, switch turns and check for checkmate
}

// Checks clicks against the 4 promotion option buttons.
// Returns true if it handled the click (so the caller should not also try to select/move a piece).
bool handlePromotionInput(void)
{
    if (!showPromotionMenu)
        return false;

    Vector2 mousePos = GetMousePosition();

    if (CheckCollisionPointRec(mousePos, promoteQueenBtn))
        promotePawn(promotionRow, promotionCol, 5); // 5 = Queen
    else if (CheckCollisionPointRec(mousePos, promoteRookBtn))
        promotePawn(promotionRow, promotionCol, 4); // 4 = Rook
    else if (CheckCollisionPointRec(mousePos, promoteBishopBtn))
        promotePawn(promotionRow, promotionCol, 3); // 3 = Bishop
    else if (CheckCollisionPointRec(mousePos, promoteKnightBtn))
        promotePawn(promotionRow, promotionCol, 2); // 2 = Knight

    // Whether or not a button was hit, consume the click so the player can't
    // sneak in a board move while the promotion popup is open.
    return true;
}

// Draws the popup with the 4 promotion options (Queen, Rook, Bishop, Knight)
void drawPromotionMenu(void)
{
    if (!showPromotionMenu)
        return;

    DrawRectangle(0, 0, BOARD_SIZE, BOARD_SIZE, Fade(BLACK, 0.6f)); // dim the board

    DrawRectangle(200, 200, 400, 400, RAYWHITE);
    DrawRectangleLines(200, 200, 400, 400, BLACK);

    string title = (promotionColor == 1 ? "White" : "Black");
    title += " pawn promotes to:";
    DrawText(title.c_str(), 230, 220, 20, BLACK);

    DrawRectangleRec(promoteQueenBtn, LIGHTGRAY);
    DrawRectangleLinesEx(promoteQueenBtn, 2, BLACK);
    DrawText("Queen", promoteQueenBtn.x + 110, promoteQueenBtn.y + 18, 20, BLACK);

    DrawRectangleRec(promoteRookBtn, LIGHTGRAY);
    DrawRectangleLinesEx(promoteRookBtn, 2, BLACK);
    DrawText("Rook", promoteRookBtn.x + 115, promoteRookBtn.y + 18, 20, BLACK);

    DrawRectangleRec(promoteBishopBtn, LIGHTGRAY);
    DrawRectangleLinesEx(promoteBishopBtn, 2, BLACK);
    DrawText("Bishop", promoteBishopBtn.x + 108, promoteBishopBtn.y + 18, 20, BLACK);

    DrawRectangleRec(promoteKnightBtn, LIGHTGRAY);
    DrawRectangleLinesEx(promoteKnightBtn, 2, BLACK);
    DrawText("Knight", promoteKnightBtn.x + 108, promoteKnightBtn.y + 18, 20, BLACK);
}
// ----------------------------------------------------------------
