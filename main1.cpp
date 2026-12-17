#include "raylib.h"

enum GameScreen
{
    SCREEN_MAIN,
    SCREEN_DIFFICULTY,
    SCREEN_SCORE,
    SCREEN_SETTINGS,
    SCREEN_GAME,
    SCREEN_GAMEOVER
};

int main()
{
    InitWindow(1280, 720, "ping pinfong");
    InitAudioDevice();
    SetTargetFPS(60);

    Sound hitSound = LoadSound("dry-fart.mp3");
    Sound wallSound = LoadSound("wal.mp3");
    Sound scoreSound = LoadSound("score.mp3");
    Sound winSound = LoadSound("win.mp3");

    Music bg1 = LoadMusicStream("bg.mp3");
    Music bg2 = LoadMusicStream("bg2.mp3");
    Music bg3 = LoadMusicStream("bg3.mp3");
    Music bg4 = LoadMusicStream("bg4.mp3");
    Music bg5 = LoadMusicStream("bg5.mp3");

    int selectedMusic = 1;
    bool musicEnabled = true;
    bool soundEnabled = true;

    SetMusicVolume(bg1, 0.5f);
    SetMusicVolume(bg2, 0.5f);
    SetMusicVolume(bg3, 0.5f);
    SetMusicVolume(bg4, 0.5f);
    SetMusicVolume(bg5, 0.5f);
    PlayMusicStream(bg1);

    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    int paddleWidth = 20;
    int paddleHeight = 120;
    int paddleSpeed = 8;
    int leftPaddleX = 20;
    int leftPaddleY = screenHeight / 2 - paddleHeight / 2;
    int rightPaddleX = screenWidth - paddleWidth - 20;
    int rightPaddleY = screenHeight / 2 - paddleHeight / 2;

    int ballRadius = 10;
    int ballX = screenWidth / 2;
    int ballY = screenHeight / 2;
    int ballSpeedX = 6;
    int ballSpeedY = 6;

    int leftScore = 0;
    int rightScore = 0;
    int winningScore = 0;
    bool paused = false;
    const char* winnerText = "WINNER WINNER CHICKEN DINNER";

    GameScreen currentScreen = SCREEN_MAIN;
    bool exitRequested = false;

    bool vsAI = false;
    int aiPaddleSpeed = 6;
    int aiDeadZone = 20;
    int difficulty = 1;

    Rectangle vsPlayerButton = { screenWidth / 2.0f - 100, 220, 200, 60 };
    Rectangle vsAIButton = { screenWidth / 2.0f - 100, 310, 200, 60 };
    Rectangle settingsButton = { screenWidth / 2.0f - 100, 400, 200, 60 };
    Rectangle exitButton = { screenWidth / 2.0f - 100, 490, 200, 60 };

    Rectangle easyButton = { screenWidth / 2.0f - 100, 170, 200, 60 };
    Rectangle mediumButton = { screenWidth / 2.0f - 100, 260, 200, 60 };
    Rectangle hardButton = { screenWidth / 2.0f - 100, 350, 200, 60 };
    Rectangle impossibleButton = { screenWidth / 2.0f - 100, 440, 200, 60 };
    Rectangle difficultyBackBtn = { screenWidth / 2.0f - 100, 530, 200, 60 };

    Rectangle play5Button = { screenWidth / 2.0f - 100, 220, 200, 60 };
    Rectangle play10Button = { screenWidth / 2.0f - 100, 310, 200, 60 };
    Rectangle play15Button = { screenWidth / 2.0f - 100, 400, 200, 60 };
    Rectangle scoreBackBtn = { screenWidth / 2.0f - 100, 490, 200, 60 };

    Rectangle bg1Button = { 500, 170, 280, 50 };
    Rectangle bg2Button = { 500, 240, 280, 50 };
    Rectangle bg3Button = { 500, 310, 280, 50 };
    Rectangle bg4Button = { 500, 380, 280, 50 };
    Rectangle bg5Button = { 500, 450, 280, 50 };
    Rectangle musicOffButton = { 500, 520, 280, 50 };
    Rectangle soundButton = { 500, 590, 280, 50 };
    Rectangle backButton = { 500, 660, 280, 50 };

    Rectangle playAgainButton = { screenWidth / 2.0f - 220, 360, 200, 60 };
    Rectangle menuButton = { screenWidth / 2.0f + 20, 360, 200, 60 };

    while (!WindowShouldClose() && !exitRequested)
    {
        UpdateMusicStream(bg1);
        UpdateMusicStream(bg2);
        UpdateMusicStream(bg3);
        UpdateMusicStream(bg4);
        UpdateMusicStream(bg5);

        Vector2 mouse = GetMousePosition();

        if (currentScreen == SCREEN_MAIN)
        {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (CheckCollisionPointRec(mouse, vsPlayerButton))
                {
                    vsAI = false;
                    currentScreen = SCREEN_SCORE;
                }
                if (CheckCollisionPointRec(mouse, vsAIButton))
                {
                    vsAI = true;
                    currentScreen = SCREEN_DIFFICULTY;
                }
                if (CheckCollisionPointRec(mouse, settingsButton))
                {
                    currentScreen = SCREEN_SETTINGS;
                }
                if (CheckCollisionPointRec(mouse, exitButton))
                {
                    exitRequested = true;
                }
            }
        }
        else if (currentScreen == SCREEN_DIFFICULTY)
        {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (CheckCollisionPointRec(mouse, easyButton))
                {
                    difficulty = 0;
                    aiPaddleSpeed = 4;
                    aiDeadZone = 30;
                    currentScreen = SCREEN_SCORE;
                }
                if (CheckCollisionPointRec(mouse, mediumButton))
                {
                    difficulty = 1;
                    aiPaddleSpeed = 6;
                    aiDeadZone = 20;
                    currentScreen = SCREEN_SCORE;
                }
                if (CheckCollisionPointRec(mouse, hardButton))
                {
                    difficulty = 2;
                    aiPaddleSpeed = 9;
                    aiDeadZone = 10;
                    currentScreen = SCREEN_SCORE;
                }
                if (CheckCollisionPointRec(mouse, impossibleButton))
                {
                    difficulty = 3;
                    aiPaddleSpeed = 13;
                    aiDeadZone = 2;
                    currentScreen = SCREEN_SCORE;
                }
                if (CheckCollisionPointRec(mouse, difficultyBackBtn))
                {
                    currentScreen = SCREEN_MAIN;
                }
            }
        }
        else if (currentScreen == SCREEN_SCORE)
        {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (CheckCollisionPointRec(mouse, play5Button))
                {
                    winningScore = 5;
                    currentScreen = SCREEN_GAME;
                }
                if (CheckCollisionPointRec(mouse, play10Button))
                {
                    winningScore = 10;
                    currentScreen = SCREEN_GAME;
                }
                if (CheckCollisionPointRec(mouse, play15Button))
                {
                    winningScore = 15;
                    currentScreen = SCREEN_GAME;
                }
                if (CheckCollisionPointRec(mouse, scoreBackBtn))
                {
                    currentScreen = vsAI ? SCREEN_DIFFICULTY : SCREEN_MAIN;
                }
            }
        }
        else if (currentScreen == SCREEN_SETTINGS)
        {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (CheckCollisionPointRec(mouse, bg1Button))
                {
                    StopMusicStream(bg2);
                    StopMusicStream(bg3);
                    StopMusicStream(bg4);
                    StopMusicStream(bg5);
                    PlayMusicStream(bg1);
                    selectedMusic = 1;
                    musicEnabled = true;
                }
                if (CheckCollisionPointRec(mouse, bg2Button))
                {
                    StopMusicStream(bg1);
                    StopMusicStream(bg3);
                    StopMusicStream(bg4);
                    StopMusicStream(bg5);
                    PlayMusicStream(bg2);
                    selectedMusic = 2;
                    musicEnabled = true;
                }
                if (CheckCollisionPointRec(mouse, bg3Button))
                {
                    StopMusicStream(bg1);
                    StopMusicStream(bg2);
                    StopMusicStream(bg4);
                    StopMusicStream(bg5);
                    PlayMusicStream(bg3);
                    selectedMusic = 3;
                    musicEnabled = true;
                }
                if (CheckCollisionPointRec(mouse, bg4Button))
                {
                    StopMusicStream(bg1);
                    StopMusicStream(bg2);
                    StopMusicStream(bg3);
                    StopMusicStream(bg5);
                    PlayMusicStream(bg4);
                    selectedMusic = 4;
                    musicEnabled = true;
                }
                if (CheckCollisionPointRec(mouse, bg5Button))
                {
                    StopMusicStream(bg1);
                    StopMusicStream(bg2);
                    StopMusicStream(bg3);
                    StopMusicStream(bg4);
                    PlayMusicStream(bg5);
                    selectedMusic = 5;
                    musicEnabled = true;
                }
                if (CheckCollisionPointRec(mouse, musicOffButton))
                {
                    StopMusicStream(bg1);
                    StopMusicStream(bg2);
                    StopMusicStream(bg3);
                    StopMusicStream(bg4);
                    StopMusicStream(bg5);
                    musicEnabled = false;
                }
                if (CheckCollisionPointRec(mouse, soundButton))
                {
                    soundEnabled = !soundEnabled;
                }
                if (CheckCollisionPointRec(mouse, backButton))
                {
                    currentScreen = SCREEN_MAIN;
                    if (musicEnabled)
                    {
                        switch (selectedMusic)
                        {
                            case 1: PlayMusicStream(bg1); break;
                            case 2: PlayMusicStream(bg2); break;
                            case 3: PlayMusicStream(bg3); break;
                            case 4: PlayMusicStream(bg4); break;
                            case 5: PlayMusicStream(bg5); break;
                        }
                    }
                }
            }
        }
        else if (currentScreen == SCREEN_GAMEOVER)
        {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (CheckCollisionPointRec(mouse, playAgainButton))
                {
                    leftScore = 0;
                    rightScore = 0;
                    leftPaddleY = screenHeight / 2 - paddleHeight / 2;
                    rightPaddleY = screenHeight / 2 - paddleHeight / 2;
                    ballX = screenWidth / 2;
                    ballY = screenHeight / 2;
                    ballSpeedX = 6;
                    ballSpeedY = 6;
                    winnerText = "Winner Winner Chicken Dinner";
                    paused = false;
                    currentScreen = SCREEN_GAME;
                    if (musicEnabled)
                    {
                        switch (selectedMusic)
                        {
                            case 1: PlayMusicStream(bg1); break;
                            case 2: PlayMusicStream(bg2); break;
                            case 3: PlayMusicStream(bg3); break;
                            case 4: PlayMusicStream(bg4); break;
                            case 5: PlayMusicStream(bg5); break;
                        }
                    }
                }
                if (CheckCollisionPointRec(mouse, menuButton))
                {
                    leftScore = 0;
                    rightScore = 0;
                    leftPaddleY = screenHeight / 2 - paddleHeight / 2;
                    rightPaddleY = screenHeight / 2 - paddleHeight / 2;
                    ballX = screenWidth / 2;
                    ballY = screenHeight / 2;
                    ballSpeedX = 6;
                    ballSpeedY = 6;
                    winningScore = 0;
                    winnerText = "Winner Winner Chicken Dinner";
                    paused = false;
                    vsAI = false;
                    currentScreen = SCREEN_MAIN;
                }
            }
        }
        else if (currentScreen == SCREEN_GAME)
        {
            if (IsKeyPressed(KEY_ESCAPE))
                paused = !paused;

            if (!paused)
            {
                if (IsKeyDown(KEY_W)) leftPaddleY -= paddleSpeed;
                if (IsKeyDown(KEY_S)) leftPaddleY += paddleSpeed;

                if (vsAI)
                {
                    int paddleCenter = rightPaddleY + paddleHeight / 2;
                    if (paddleCenter < ballY - aiDeadZone)
                        rightPaddleY += aiPaddleSpeed;
                    else if (paddleCenter > ballY + aiDeadZone)
                        rightPaddleY -= aiPaddleSpeed;
                }
                else
                {
                    if (IsKeyDown(KEY_UP)) rightPaddleY -= paddleSpeed;
                    if (IsKeyDown(KEY_DOWN)) rightPaddleY += paddleSpeed;
                }

                if (leftPaddleY < 0) leftPaddleY = 0;
                if (leftPaddleY > screenHeight - paddleHeight) leftPaddleY = screenHeight - paddleHeight;
                if (rightPaddleY < 0) rightPaddleY = 0;
                if (rightPaddleY > screenHeight - paddleHeight) rightPaddleY = screenHeight - paddleHeight;

                ballX += ballSpeedX;
                ballY += ballSpeedY;

                if (ballY - ballRadius <= 0)
                {
                    ballY = ballRadius;
                    ballSpeedY = -ballSpeedY;
                    if (soundEnabled) PlaySound(wallSound);
                }
                if (ballY + ballRadius >= screenHeight)
                {
                    ballY = screenHeight - ballRadius;
                    ballSpeedY = -ballSpeedY;
                    if (soundEnabled) PlaySound(wallSound);
                }

                Rectangle leftPaddle = { (float)leftPaddleX, (float)leftPaddleY, (float)paddleWidth, (float)paddleHeight };
                Rectangle rightPaddle = { (float)rightPaddleX, (float)rightPaddleY, (float)paddleWidth, (float)paddleHeight };
                Vector2 ballCenter = { (float)ballX, (float)ballY };

                if (CheckCollisionCircleRec(ballCenter, ballRadius, leftPaddle))
                {
                    ballX = leftPaddleX + paddleWidth + ballRadius;
                    ballSpeedX = -ballSpeedX;
                    if (soundEnabled) PlaySound(hitSound);
                    if (ballSpeedX > 0) ballSpeedX++; else ballSpeedX--;
                    if (ballSpeedY > 0) ballSpeedY++; else ballSpeedY--;
                }

                if (CheckCollisionCircleRec(ballCenter, ballRadius, rightPaddle))
                {
                    ballX = rightPaddleX - ballRadius;
                    ballSpeedX = -ballSpeedX;
                    if (soundEnabled) PlaySound(hitSound);
                    if (ballSpeedX > 0) ballSpeedX++; else ballSpeedX--;
                    if (ballSpeedY > 0) ballSpeedY++; else ballSpeedY--;
                }

                if (ballX + ballRadius < 0)
                {
                    rightScore++;
                    if (soundEnabled) PlaySound(scoreSound);
                    ballX = screenWidth / 2;
                    ballY = screenHeight / 2;
                    ballSpeedX = 6;
                    ballSpeedY = 6;
                }
                if (ballX - ballRadius > screenWidth)
                {
                    leftScore++;
                    if (soundEnabled) PlaySound(scoreSound);
                    ballX = screenWidth / 2;
                    ballY = screenHeight / 2;
                    ballSpeedX = -6;
                    ballSpeedY = 6;
                }

                if (leftScore >= winningScore)
                {
                    winnerText = vsAI ? "YOU WIN!" : "LEFT PLAYER WINS!";
                    if (soundEnabled) PlaySound(winSound);
                    currentScreen = SCREEN_GAMEOVER;
                    paused = false;
                }
                if (rightScore >= winningScore)
                {
                    winnerText = vsAI ? "AI WINS!" : "RIGHT PLAYER WINS!";
                    if (soundEnabled) PlaySound(winSound);
                    currentScreen = SCREEN_GAMEOVER;
                    paused = false;
                }
            }
        }

        BeginDrawing();

        if (currentScreen == SCREEN_MAIN)
        {
            ClearBackground(DARKGREEN);
            DrawText("PONG", screenWidth / 2 - 90, 60, 70, WHITE);
            DrawText("Choose Mode", screenWidth / 2 - 110, 150, 30, WHITE);

            Color vsPlayerColor = CheckCollisionPointRec(mouse, vsPlayerButton) ? GRAY : DARKGRAY;
            Color vsAIColor = CheckCollisionPointRec(mouse, vsAIButton) ? GRAY : DARKGRAY;
            Color settingsColor = CheckCollisionPointRec(mouse, settingsButton) ? BLUE : DARKBLUE;
            Color exitColor = CheckCollisionPointRec(mouse, exitButton) ? MAROON : (Color){ 120, 20, 20, 255 };

            DrawRectangleRec(vsPlayerButton, vsPlayerColor);
            DrawRectangleRec(vsAIButton, vsAIColor);
            DrawRectangleRec(settingsButton, settingsColor);
            DrawRectangleRec(exitButton, exitColor);
            DrawRectangleLinesEx(vsPlayerButton, 3, WHITE);
            DrawRectangleLinesEx(vsAIButton, 3, WHITE);
            DrawRectangleLinesEx(settingsButton, 3, WHITE);
            DrawRectangleLinesEx(exitButton, 3, WHITE);

            DrawText("PLAY VS PLAYER", vsPlayerButton.x + 10, vsPlayerButton.y + 15, 27, WHITE);
            DrawText("PLAY VS AI", vsAIButton.x + 35, vsAIButton.y + 15, 27, WHITE);
            DrawText("SETTINGS", settingsButton.x + 28, settingsButton.y + 15, 30, WHITE);
            DrawText("EXIT", exitButton.x + 65, exitButton.y + 15, 30, WHITE);
        }
        else if (currentScreen == SCREEN_DIFFICULTY)
        {
            ClearBackground(DARKGREEN);
            DrawText("SELECT DIFFICULTY", screenWidth / 2 - 220, 80, 40, WHITE);

            Color easyColor = CheckCollisionPointRec(mouse, easyButton) ? GRAY : DARKGRAY;
            Color mediumColor = CheckCollisionPointRec(mouse, mediumButton) ? GRAY : DARKGRAY;
            Color hardColor = CheckCollisionPointRec(mouse, hardButton) ? GRAY : DARKGRAY;
            Color impossibleColor = CheckCollisionPointRec(mouse, impossibleButton) ? GRAY : DARKGRAY;
            Color backColor = CheckCollisionPointRec(mouse, difficultyBackBtn) ? BLUE : DARKBLUE;

            DrawRectangleRec(easyButton, easyColor);
            DrawRectangleRec(mediumButton, mediumColor);
            DrawRectangleRec(hardButton, hardColor);
            DrawRectangleRec(impossibleButton, impossibleColor);
            DrawRectangleRec(difficultyBackBtn, backColor);
            DrawRectangleLinesEx(easyButton, 3, WHITE);
            DrawRectangleLinesEx(mediumButton, 3, WHITE);
            DrawRectangleLinesEx(hardButton, 3, WHITE);
            DrawRectangleLinesEx(impossibleButton, 3, WHITE);
            DrawRectangleLinesEx(difficultyBackBtn, 3, WHITE);

            DrawText("EASY", easyButton.x + 65, easyButton.y + 15, 30, WHITE);
            DrawText("MEDIUM", mediumButton.x + 45, mediumButton.y + 15, 30, WHITE);
            DrawText("HARD", hardButton.x + 65, hardButton.y + 15, 30, WHITE);
            DrawText("IMPOSSIBLE", impossibleButton.x + 12, impossibleButton.y + 15, 30, WHITE);
            DrawText("BACK", difficultyBackBtn.x + 65, difficultyBackBtn.y + 15, 30, WHITE);
        }
        else if (currentScreen == SCREEN_SCORE)
        {
            ClearBackground(DARKGREEN);
            DrawText("Choose Winning Score", screenWidth / 2 - 170, 150, 30, WHITE);

            Color play5Color = CheckCollisionPointRec(mouse, play5Button) ? GRAY : DARKGRAY;
            Color play10Color = CheckCollisionPointRec(mouse, play10Button) ? GRAY : DARKGRAY;
            Color play15Color = CheckCollisionPointRec(mouse, play15Button) ? GRAY : DARKGRAY;
            Color backColor = CheckCollisionPointRec(mouse, scoreBackBtn) ? BLUE : DARKBLUE;

            DrawRectangleRec(play5Button, play5Color);
            DrawRectangleRec(play10Button, play10Color);
            DrawRectangleRec(play15Button, play15Color);
            DrawRectangleRec(scoreBackBtn, backColor);
            DrawRectangleLinesEx(play5Button, 3, WHITE);
            DrawRectangleLinesEx(play10Button, 3, WHITE);
            DrawRectangleLinesEx(play15Button, 3, WHITE);
            DrawRectangleLinesEx(scoreBackBtn, 3, WHITE);

            DrawText("PLAY TO 5", play5Button.x + 30, play5Button.y + 15, 30, WHITE);
            DrawText("PLAY TO 10", play10Button.x + 20, play10Button.y + 15, 30, WHITE);
            DrawText("PLAY TO 15", play15Button.x + 20, play15Button.y + 15, 30, WHITE);
            DrawText("BACK", scoreBackBtn.x + 65, scoreBackBtn.y + 15, 30, WHITE);
        }
        else if (currentScreen == SCREEN_SETTINGS)
        {
            ClearBackground(DARKGRAY);

            Color bg1Color = (selectedMusic == 1 && musicEnabled) ? GREEN : DARKBLUE;
            Color bg2Color = (selectedMusic == 2 && musicEnabled) ? GREEN : DARKBLUE;
            Color bg3Color = (selectedMusic == 3 && musicEnabled) ? GREEN : DARKBLUE;
            Color bg4Color = (selectedMusic == 4 && musicEnabled) ? GREEN : DARKBLUE;
            Color bg5Color = (selectedMusic == 5 && musicEnabled) ? GREEN : DARKBLUE;
            Color musicOffColor = musicEnabled ? MAROON : RED;
            Color soundColor = soundEnabled ? GREEN : RED;

            DrawRectangleRec(bg1Button, bg1Color);
            DrawRectangleRec(bg2Button, bg2Color);
            DrawRectangleRec(bg3Button, bg3Color);
            DrawRectangleRec(bg4Button, bg4Color);
            DrawRectangleRec(bg5Button, bg5Color);
            DrawRectangleRec(musicOffButton, musicOffColor);
            DrawRectangleRec(soundButton, soundColor);
            DrawRectangleRec(backButton, GRAY);
            DrawRectangleLinesEx(bg1Button, 2, WHITE);
            DrawRectangleLinesEx(bg2Button, 2, WHITE);
            DrawRectangleLinesEx(bg3Button, 2, WHITE);
            DrawRectangleLinesEx(bg4Button, 2, WHITE);
            DrawRectangleLinesEx(bg5Button, 2, WHITE);
            DrawRectangleLinesEx(musicOffButton, 2, WHITE);
            DrawRectangleLinesEx(soundButton, 2, WHITE);
            DrawRectangleLinesEx(backButton, 2, WHITE);

            DrawText("GAME SETTINGS", screenWidth / 2 - 190, 40, 60, YELLOW);
            DrawLine(350, 120, 930, 120, WHITE);
            DrawText("BACKGROUND MUSIC 1", bg1Button.x + 15, bg1Button.y + 12, 25, WHITE);
            DrawText("BACKGROUND MUSIC 2", bg2Button.x + 15, bg2Button.y + 12, 25, WHITE);
            DrawText("BACKGROUND MUSIC 3", bg3Button.x + 15, bg3Button.y + 12, 25, WHITE);
            DrawText("BACKGROUND MUSIC 4", bg4Button.x + 15, bg4Button.y + 12, 25, WHITE);
            DrawText("BACKGROUND MUSIC 5", bg5Button.x + 15, bg5Button.y + 12, 25, WHITE);
            DrawText("TURN MUSIC OFF", musicOffButton.x + 40, musicOffButton.y + 12, 25, WHITE);
            DrawText(TextFormat("SOUND EFFECTS : %s", soundEnabled ? "ON" : "OFF"), soundButton.x + 20, soundButton.y + 12, 25, WHITE);
            DrawText("BACK", backButton.x + 90, backButton.y + 12, 30, WHITE);
            DrawText("Click a music button to instantly change the background music.", 320, 685, 20, LIGHTGRAY);
        }
        else if (currentScreen == SCREEN_GAMEOVER)
        {
            ClearBackground(BLACK);
            DrawText("GAME OVER", screenWidth / 2 - 180, 70, 70, RED);
            DrawText(winnerText, screenWidth / 2 - 220, 180, 50, WHITE);
            DrawText(TextFormat("Final Score %d : %d", leftScore, rightScore), screenWidth / 2 - 120, 260, 40, YELLOW);

            DrawRectangleRec(playAgainButton, DARKGREEN);
            DrawRectangleRec(menuButton, DARKBLUE);
            DrawRectangleLinesEx(playAgainButton, 3, WHITE);
            DrawRectangleLinesEx(menuButton, 3, WHITE);

            DrawText("PLAY AGAIN", playAgainButton.x + 20, playAgainButton.y + 18, 30, WHITE);
            DrawText("MAIN MENU", menuButton.x + 18, menuButton.y + 18, 30, WHITE);
        }
        else
        {
            ClearBackground(GREEN);
            DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, WHITE);
            DrawLine(0, 0, screenWidth, 0, WHITE);
            DrawLine(0, screenHeight - 1, screenWidth, screenHeight - 1, WHITE);
            DrawRectangle(leftPaddleX, leftPaddleY, paddleWidth, paddleHeight, WHITE);
            DrawRectangle(rightPaddleX, rightPaddleY, paddleWidth, paddleHeight, WHITE);
            DrawCircle(ballX, ballY, ballRadius, BLUE);
            DrawText(TextFormat("%d", leftScore), screenWidth / 4, 20, 50, WHITE);
            DrawText(TextFormat("%d", rightScore), screenWidth * 3 / 4, 20, 50, WHITE);
            DrawText(TextFormat("Playing to %d", winningScore), screenWidth / 2 - 90, 20, 25, YELLOW);

            if (vsAI)
            {
                const char* diffNames[] = { "EASY", "MEDIUM", "HARD", "IMPOSSIBLE" };
                DrawText(TextFormat("AI: %s", diffNames[difficulty]), screenWidth - 220, screenHeight - 40, 25, YELLOW);
            }

            if (paused)
            {
                DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));
                DrawText("PAUSED", screenWidth / 2 - 120, screenHeight / 2 - 50, 60, WHITE);
                DrawText("Press ESC to Resume", screenWidth / 2 - 180, screenHeight / 2 + 20, 30, YELLOW);
            }
        }

        EndDrawing();
    }

    StopMusicStream(bg1);
    StopMusicStream(bg2);
    StopMusicStream(bg3);
    StopMusicStream(bg4);
    StopMusicStream(bg5);
    UnloadMusicStream(bg1);
    UnloadMusicStream(bg2);
    UnloadMusicStream(bg3);
    UnloadMusicStream(bg4);
    UnloadMusicStream(bg5);
    UnloadSound(hitSound);
    UnloadSound(wallSound);
    UnloadSound(scoreSound);
    UnloadSound(winSound);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
