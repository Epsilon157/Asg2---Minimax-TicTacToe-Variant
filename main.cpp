#include <iostream>
#include <vector>
using namespace std;
// Gamestate class
class GameState
{
public:
    vector<int> p1Nums;
    vector<int> p2Nums;
    vector<int> availableNums;
    bool isP1;
};
// Return: 0 means draw, -1 means player 1 wins, 1 means player 2 wins, and 2 means no result
int checkStatus(GameState gameState)
{
    for (int i = 0; i < gameState.p1Nums.size(); i++)
    {
        for (int j = i + 1; j < gameState.p1Nums.size(); j++)
        {
            for (int k = j + 1; k < gameState.p1Nums.size(); k++)
            {
                if (gameState.p1Nums[i] + gameState.p1Nums[j] + gameState.p1Nums[k] == 15)
                {
                    return -1;
                }
            }
        }
    }

    for (int i = 0; i < gameState.p2Nums.size(); i++)
    {
        for (int j = i + 1; j < gameState.p2Nums.size(); j++)
        {
            for (int k = j + 1; k < gameState.p2Nums.size(); k++)
            {
                if (gameState.p2Nums[i] + gameState.p2Nums[j] + gameState.p2Nums[k] == 15)
                {
                    return 1;
                }
            }
        }
    }
    if (gameState.availableNums.empty())
    {
        return 0;
    }

    return 2;
}
//
GameState doMove(GameState gameState, int move)
{
    if (gameState.isP1)
    {
        gameState.p1Nums.push_back(move);
    }
    else
    {
        gameState.p2Nums.push_back(move);
    }

    gameState.isP1 = !gameState.isP1;

    for (int i = 0; i < gameState.availableNums.size(); i++)
    {
        if (gameState.availableNums[i] == move)
        {
            gameState.availableNums.erase(gameState.availableNums.begin() + i);
            break;
        }
    }

    return gameState;
}
//
void playerTurn(GameState &gameState)
{
    int playerNum, temp;
    if (gameState.isP1)
    {
        playerNum = 1;
    }
    else
    {
        playerNum = 2;
    }
    // printf("%i\n", playerNum);
    while (true)
    {
        printf("Player %i Choose a Number From: ", playerNum);
        for (int i = 0; i < gameState.availableNums.size(); i++)
        {
            printf("%i ", gameState.availableNums[i]);
        }
        cout << "\n";
        cin >> temp;

        bool flag = false;
        for (int i = 0; i < gameState.availableNums.size(); i++)
        {
            if (temp == gameState.availableNums[i])
            {
                flag = true;
                // checkStatus(playerNum, playerNums);
                break;
            }
        }

        if (flag)
        {
            gameState = doMove(gameState, temp);
            break;
        }
        else
        {
            printf("That number is not available\n");
        }
    }

    // checkStatus(gameState);
    return;
}
// Player 1 is min, player 2 is max
int minimax(GameState gameState, int depth, bool maxPlayer)
{
    int toReturn = checkStatus(gameState);
    // GameState is ongoing
    if (toReturn != 2)
    {
        return toReturn;
    }

    if (maxPlayer)
    {
        int optimalValue = -100;
        for (int choice : gameState.availableNums)
        {
            GameState nextState = doMove(gameState, choice);
            int val = minimax(nextState, depth + 1, false);
            optimalValue = max(optimalValue, val);
        }

        return optimalValue;
    }
    else
    {
        int optimalValue = 100;
        for (int choice : gameState.availableNums)
        {
            GameState nextState = doMove(gameState, choice);
            int val = minimax(nextState, depth + 1, true);
            optimalValue = min(optimalValue, val);
        }
        return optimalValue;
    }

    // return 0;
}
int minimaxBestMove(GameState gameState)
{
    int optimalChoice = -1;

    if (!gameState.isP1)
    {
        int optimalValue = -100;
        for(int choice : gameState.availableNums){
            GameState nextState = doMove(gameState, choice);
            int choiceValue = minimax(nextState, 0, false);

            if(choiceValue > optimalValue){
                optimalValue = choiceValue;
                optimalChoice = choice;
            }
        }
    }
    else
    {
        int optimalValue = 100;
        for(int choice : gameState.availableNums){
            GameState nextState = doMove(gameState, choice);
            int choiceValue = minimax(nextState, 0, true);

            if(choiceValue < optimalValue){
                optimalValue = choiceValue;
                optimalChoice = choice;
            }
        }
    }
    return optimalChoice;
}
//
int main(int argc, char *argv[])
{
    GameState gameState;
    gameState.availableNums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    gameState.p1Nums = {};
    gameState.p2Nums = {};
    gameState.isP1 = true;
    int gameType;

    bool flag = true;
    while (flag)
    {
        printf("What type of game would you like to play?\n0: Player VS Player\n1: Player VS AI\n2: AI VS AI\n");
        cin >> gameType;
        if (gameType == 0 || gameType == 1 || gameType == 2)
        {
            flag = false;
        }
        else
        {
            printf("Invalid selection\n");
        }
    }

    printf("-------------\n| 2 | 7 | 6 |\n-------------\n| 9 | 5 | 1 |\n-------------\n| 4 | 3 | 8 |\n-------------\n");
    // PVP
    if (gameType == 0)
    {
        while (!gameState.availableNums.empty())
        {
            playerTurn(gameState);
            if (gameState.p1Nums.size() >= 3 || gameState.p2Nums.size() >= 3)
            {
                int tempResult = checkStatus(gameState);
                if (tempResult == 0)
                {
                    printf("The match is a draw... \n");
                    return 0;
                }
                else if (tempResult == -1)
                {
                    printf("Player 1 is the winner!\n");
                    return 0;
                }
                else if (tempResult == 1)
                {
                    printf("Player 2 is the winner!\n");
                    return 0;
                }
            }
        }
        return 0;
    }
    // PVAI
    else if (gameType == 1)
    {
        while (!gameState.availableNums.empty())
        {
            if (gameState.isP1)
            {
                playerTurn(gameState);
            }
            else
            {
                int move = minimaxBestMove(gameState);
                printf("AI picked %i\n", move);
                gameState = doMove(gameState, move);
            }
            int tempResult = checkStatus(gameState);
            if (tempResult == 0)
            {
                printf("The match is a draw... \n");
                return 0;
            }
            else if (tempResult == -1)
            {
                printf("Player 1 is the winner!\n");
                return 0;
            }
            else if (tempResult == 1)
            {
                printf("Player 2 is the winner!\n");
                return 0;
            }
        }
        return 0;
    }
    // AIVAI
    else if (gameType == 2)
    {
        while (!gameState.availableNums.empty())
        {
            if (gameState.isP1)
            {
                printf("Player 1 chooses: ");
            }
            else
            {
                printf("Player 2 chooses: ");
            }
            int move = minimaxBestMove(gameState);
            printf("%i\n", move);
            gameState = doMove(gameState, move);
            int tempResult = checkStatus(gameState);
            if (tempResult == 0)
            {
                printf("The match is a draw... \n");
                return 0;
            }
            else if (tempResult == -1)
            {
                printf("Player 1 is the winner!\n");
                return 0;
            }
            else if (tempResult == 1)
            {
                printf("Player 2 is the winner!\n");
                return 0;
            }
        }
    }

    return 0;
}
