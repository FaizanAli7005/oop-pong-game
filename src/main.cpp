#include<iostream>
#include<raylib.h>
#include<fstream>
#include<string>

using namespace std;

const int screenWidth = 1280;
const int screenHeight = 720;
const char* scoreFilePath = "scores.txt";
const char* paddleHitSoundPath = "assets/Paddle_Sound.wav";
const char* ballMissSoundPath = "assets/Ball_Miss_Sound.wav";
Sound ballMissSound;

Color Green = Color{ 38, 185,154,255 };
Color Dark_Green = Color{ 20, 160,133,255 };
Color Light_Green = Color{ 129, 204,184,255 };
Color Yellow = Color{ 243, 213,91,255 };

int playerScore = 0, opponentScore = 0;
string playerName = "Player 1", opponentName = "AI";

enum GameMode { MENU, HUMAN_VS_AI, HUMAN_VS_HUMAN, GAME_OVER, VIEW_SCORES };

class GameBall
{
public:
    int ballRadius;
    float ballX, ballY;
    int speedX, speedY;
    void Draw()
    {
        DrawCircle(ballX, ballY, ballRadius, Yellow);
    }
    void Update()
    {
        ballX += speedX;
        ballY += speedY;

        if (ballY + ballRadius >= GetScreenHeight() || ballY - ballRadius <= 0)
        {
            speedY *= -1;
        }
        if (ballX + ballRadius >= GetScreenWidth())
        {
            opponentScore += 1;
            PlaySound(ballMissSound);
            ResetBall();
        }
        if (ballX - ballRadius <= 0)
        {
            playerScore += 1;
            PlaySound(ballMissSound);
            ResetBall();
        }
    }
    void ResetBall()
    {
        ballX = GetScreenWidth() / 2;
        ballY = GetScreenHeight() / 2;

        int speed_choices[2] = { -1,1 };
        speedX *= speed_choices[GetRandomValue(0, 1)];
        speedY *= speed_choices[GetRandomValue(0, 1)];
    }
};

class PaddleBase
{
public:
    float paddleX, paddleY;
    int paddleWidth, paddleHeight;
    int paddleSpeed;

    void Draw()
    {
        DrawRectangleRounded(Rectangle{ paddleX,paddleY,(float)paddleWidth,(float)paddleHeight }, 0.8, 0, WHITE);
    }
    void Limiter()
    {
        if (paddleY <= 0)
        {
            paddleY = 0;
        }
        if (paddleY + paddleHeight >= GetScreenHeight())
        {
            paddleY = GetScreenHeight() - paddleHeight;
        }
    }
    virtual void Update()
    {
        if (IsKeyDown(KEY_UP))
        {
            paddleY -= paddleSpeed;
        }
        if (IsKeyDown(KEY_DOWN))
        {
            paddleY += paddleSpeed;
        }
        Limiter();
    }
};

class LeftPaddle : public PaddleBase
{
public:
    void Update()
    {
        if (IsKeyDown(KEY_W))
        {
            paddleY -= paddleSpeed;
        }
        if (IsKeyDown(KEY_S))
        {
            paddleY += paddleSpeed;
        }
        Limiter();
    }
};

class AIPaddle : public PaddleBase
{
public:
    void Update(float ballY)
    {
        if (paddleY + paddleHeight / 2 > ballY)
        {
            paddleY -= paddleSpeed;
        }
        if (paddleY + paddleHeight / 2 <= ballY)
        {
            paddleY += paddleSpeed;
        }
        Limiter();
    }
};

class ScoreKeeper
{
public:
    void SaveScore(string name, int score)
    {
        ifstream in(scoreFilePath);
        string line, savedName;
        int savedScore;
        bool found = false;

        while (getline(in, line))
        {
            size_t pos = line.find(":");
            savedName = line.substr(0, pos);
            savedScore = stoi(line.substr(pos + 1));
            if (savedName == name && score > savedScore)
            {
                found = true;
                break;
            }
        }
        in.close();

        ofstream out(scoreFilePath, ios::app);
        if (!found)
        {
            out << name << ":" << score << "\n";
        }
        out.close();
    }
};

class MainMenu
{
public:
    void Draw()
    {
        ClearBackground(Dark_Green);
        DrawText("Pong Game", GetScreenWidth() / 2 - MeasureText("Pong Game", 60) / 2, 100, 60, WHITE);
        DrawText("1. Human vs AI", GetScreenWidth() / 2 - MeasureText("1. Human vs AI", 40) / 2, 300, 40, WHITE);
        DrawText("2. Human vs Human", GetScreenWidth() / 2 - MeasureText("2. Human vs Human", 40) / 2, 350, 40, WHITE);
        DrawText("3. View Scores", GetScreenWidth() / 2 - MeasureText("3. View Scores", 40) / 2, 400, 40, WHITE);
    }
    void DrawScores()
    {
        ClearBackground(Dark_Green);
        DrawText("High Scores", GetScreenWidth() / 2 - MeasureText("High Scores", 60) / 2, 100, 60, WHITE);

        ifstream in(scoreFilePath);
        string line;
        int yPosition = 200;
        bool hasScores = false;

        while (getline(in, line))
        {
            hasScores = true;
            DrawText(line.c_str(), GetScreenWidth() / 2 - MeasureText(line.c_str(), 40) / 2, yPosition, 40, WHITE);
            yPosition += 50;
        }
        in.close();

        if (!hasScores)
        {
            DrawText("No scores yet!", GetScreenWidth() / 2 - MeasureText("No scores yet!", 40) / 2, 200, 40, WHITE);
        }

        DrawText("Press ENTER to Menu", GetScreenWidth() / 2 - MeasureText("Press ENTER to Menu", 40) / 2, 500, 40, WHITE);
    }
    GameMode Update()
    {
        if (IsKeyPressed(KEY_ONE))
        {
            return HUMAN_VS_AI;
        }
        if (IsKeyPressed(KEY_TWO))
        {
            return HUMAN_VS_HUMAN;
        }
        if (IsKeyPressed(KEY_THREE))
        {
            return VIEW_SCORES;
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            return MENU;
        }
        return MENU;
    }
};

class GameOverScreen
{
public:
    void Draw(string winner)
    {
        ClearBackground(Dark_Green);
        DrawText("Game Over", GetScreenWidth() / 2 - MeasureText("Game Over", 60) / 2, 100, 60, WHITE);
        DrawText((winner + " Wins!").c_str(), GetScreenWidth() / 2 - MeasureText((winner + " Wins!").c_str(), 40) / 2, 300, 40, WHITE);
        DrawText("Press ENTER to Menu", GetScreenWidth() / 2 - MeasureText("Press ENTER to Menu", 40) / 2, 400, 40, WHITE);
    }
    GameMode Update()
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            return MENU;
        }
        return GAME_OVER;
    }
};

GameBall gameBall;
PaddleBase rightPaddle;
LeftPaddle leftPaddle;
AIPaddle aiPaddle;
MainMenu mainMenu;
GameOverScreen gameOverScreen;
ScoreKeeper scoreKeeper;
Sound paddleHitSound;
GameMode currentgamemode = MENU;

int main()
{
    InitWindow(screenWidth, screenHeight, "Pong Game Project");
    InitAudioDevice();
    SetMasterVolume(1.0f);
    SetTargetFPS(60);

    paddleHitSound = LoadSound(paddleHitSoundPath);
    ballMissSound = LoadSound(ballMissSoundPath);

    GameMode gameMode = MENU;

    gameBall.ballX = screenWidth / 2;
    gameBall.ballY = screenHeight / 2;
    gameBall.ballRadius = 10;
    gameBall.speedX = 7;
    gameBall.speedY = 7;

    rightPaddle.paddleWidth = 12;
    rightPaddle.paddleHeight = 60;
    rightPaddle.paddleX = screenWidth - rightPaddle.paddleWidth - 5;
    rightPaddle.paddleY = screenHeight / 2 - rightPaddle.paddleHeight / 2;
    rightPaddle.paddleSpeed = 6;

    leftPaddle.paddleWidth = 12;
    leftPaddle.paddleHeight = 60;
    leftPaddle.paddleX = 5;
    leftPaddle.paddleY = screenHeight / 2 - leftPaddle.paddleHeight / 2;
    leftPaddle.paddleSpeed = 6;

    aiPaddle.paddleWidth = 12;
    aiPaddle.paddleHeight = 60;
    aiPaddle.paddleX = 5;
    aiPaddle.paddleY = screenHeight / 2 - aiPaddle.paddleHeight / 2;
    aiPaddle.paddleSpeed = 6;

    while (WindowShouldClose() == false)
    {
        BeginDrawing();

        if (gameMode == MENU)
        {
            mainMenu.Draw();
            gameMode = mainMenu.Update();
            if (gameMode != MENU && gameMode != VIEW_SCORES)
            {
                currentgamemode = gameMode;
                playerScore = 0;
                opponentScore = 0;
                gameBall.ResetBall();
            }
        }
        else if (gameMode == VIEW_SCORES)
        {
            mainMenu.DrawScores();
            if (IsKeyPressed(KEY_ENTER))
            {
                gameMode = MENU;
            }
        }
        else if (gameMode == GAME_OVER)
        {
            string winner;
            if (currentgamemode == HUMAN_VS_AI)
            {
                winner = (playerScore == 10) ? playerName : opponentName;
            }
            else
            {
                winner = (playerScore == 10) ? "Player 2" : "Player 1";
            }

            gameOverScreen.Draw(winner);
            gameMode = gameOverScreen.Update();
            if (gameMode == MENU)
            {
                scoreKeeper.SaveScore(playerName, playerScore);
                if (currentgamemode == HUMAN_VS_AI)
                {
                    scoreKeeper.SaveScore(opponentName, opponentScore);
                }
                else
                {
                    scoreKeeper.SaveScore("Player 2", opponentScore);
                }
            }
        }
        else
        {
            gameBall.Update();
            rightPaddle.Update();
            if (gameMode == HUMAN_VS_AI)
            {
                aiPaddle.Update(gameBall.ballY);
            }
            else
            {
                leftPaddle.Update();
            }

            if (CheckCollisionCircleRec(Vector2{ gameBall.ballX, gameBall.ballY }, gameBall.ballRadius, Rectangle{ rightPaddle.paddleX, rightPaddle.paddleY, (float)rightPaddle.paddleWidth, (float)rightPaddle.paddleHeight }))
            {
                gameBall.speedX *= -1;
                PlaySound(paddleHitSound);
            }
            if (gameMode == HUMAN_VS_AI)
            {
                if (CheckCollisionCircleRec(Vector2{ gameBall.ballX, gameBall.ballY }, gameBall.ballRadius, Rectangle{ aiPaddle.paddleX, aiPaddle.paddleY, (float)aiPaddle.paddleWidth, (float)aiPaddle.paddleHeight }))
                {
                    gameBall.speedX *= -1;
                    PlaySound(paddleHitSound);
                }
            }
            else
            {
                if (CheckCollisionCircleRec(Vector2{ gameBall.ballX, gameBall.ballY }, gameBall.ballRadius, Rectangle{ leftPaddle.paddleX, leftPaddle.paddleY, (float)leftPaddle.paddleWidth, (float)leftPaddle.paddleHeight }))
                {
                    gameBall.speedX *= -1;
                    PlaySound(paddleHitSound);
                }
            }

            if (playerScore >= 10 || opponentScore >= 10)
            {
                gameMode = GAME_OVER;
            }

            ClearBackground(Dark_Green);
            DrawRectangle(screenWidth / 2, 0, screenWidth / 2, screenHeight, Green);
            DrawCircle(screenWidth / 2, screenHeight / 2, 70, Light_Green);
            DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, WHITE);
            gameBall.Draw();
            rightPaddle.Draw();
            if (gameMode == HUMAN_VS_AI)
            {
                aiPaddle.Draw();
            }
            else
            {
                leftPaddle.Draw();
            }
            DrawText(TextFormat("%i", opponentScore), screenWidth / 4 - 20, 20, 80, WHITE);
            DrawText(TextFormat("%i", playerScore), 3 * screenWidth / 4 - 20, 20, 80, WHITE);
        }
        EndDrawing();
    }

    UnloadSound(paddleHitSound);
    UnloadSound(ballMissSound);
    CloseAudioDevice();
    CloseWindow();
}
