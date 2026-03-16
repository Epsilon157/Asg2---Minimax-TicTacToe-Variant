#include <iostream>
#include <vector>
using namespace std;
//
vector<int> playerTurn(int playerNum, vector<int>& availableNums, vector<int>& playerNums){
    begin:
    printf("Player %i Choose a Number From: ", playerNum);
    for(int i = 0; i < availableNums.size(); i++){
        printf("%i ", availableNums[i]);    
    }
    cout << "\n";
    int temp;
    cin >> temp;

    bool flag = false;
    for(int i = 0; i < availableNums.size(); i++){
        if(temp == availableNums[i]){
            flag = true;
            break;
        }
    }

    if(flag){
        playerNums.push_back(temp);
    }
    else{
        printf("That number is not available\n");
        goto begin;
    }

    for(int i = 0; i < availableNums.size(); i++){
        if(availableNums[i] == temp){
            availableNums.erase(availableNums.begin() + i);
        }
    }
    
    return playerNums;
}
//
int checkStatus(vector<int>& p1Nums, vector<int>& p2Nums){
    int p1Total = 0, p2Total = 0;
    for(int i = 0; i < p1Nums.size(); i++){
        p1Total += p1Nums[i];
    }
    for(int i = 0; i < p2Nums.size(); i++){
        p2Total += p2Nums[i];
    }
    //printf("%i, %i", p1Total, p2Total);
    if(p1Total == 15){
        printf("Player 1 is the winner!\n");
        return 1;
    }
    else if(p2Total == 15){
        printf("Player 2 is the winner!\n");
        return 2;
    }
    else return 0;
}
//
int main(int argc, char *argv[]){
    vector<int> availableNums = {1,2,3,4,5,6,7,8,9};
    vector<int> p1Nums = {};
    vector<int> p2Nums = {};
    int currPlayer = 1;
 
    while(p1Nums.size() < 3 || p2Nums.size() < 3){
        if(currPlayer == 1){
            playerTurn(currPlayer, availableNums, p1Nums);
            currPlayer = 2;
        }
        else{
            playerTurn(currPlayer, availableNums, p2Nums);
            currPlayer = 1;
        }
        if(p1Nums.size() == 3 || p2Nums.size() == 3){
            int temp = checkStatus(p1Nums, p2Nums);
            if(temp == 1){
                //printf("Player 1 is the winner!\n");
                return 0;
            }
            else if(temp == 2){
                //printf("Player 2 is the winner!\n");
                return 0;
            }
        }
    }

    printf("The match is a draw...\n");

    return 0;
}

