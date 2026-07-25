#include<iostream>
using namespace std;
const int SIZE = 3;

void displayBoard(char board[SIZE][SIZE])//display the board
{
    for(int i = 0; i < SIZE; i++)//loop to traverse through the 2d array
    {
        for(int j = 0; j < SIZE; j++)
        {
            cout<<board[i][j]<<"   "; // printing
        }
        cout<<endl;
        cout<<endl;
    }
}

void initializeBoard(char board[SIZE][SIZE])
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            board[i][j] = '1'+(i*SIZE + j);
        }
    }
}
bool gameContinue(char board[SIZE][SIZE])//checks winning condition and draw
{
    for(int i = 0; i<SIZE; i++)//traversing through the row and column to check if all elements are equal , and are valid x and y
    {
        if((board[i][0]==board[i][1] && board[i][0]==board[i][2]) && (board[i][0]=='X' || board[i][0] == 'O' ))
        {
            return false;
        }
        else if((board[0][i]==board[1][i] && board[0][i]==board[2][i]) && (board[0][i]=='X' || board[0][i] == 'O' ))
        {
            return false;
        }
    }
    if((board[0][0]==board[1][1] && board[1][1]==board[2][2]) && (board[0][0]=='O' || board[0][0] == 'X' ))//checking diagonals
    {
        return false;
    }
    else if((board[0][2]==board[1][1] && board[1][1]==board[2][0]) && (board[0][2]=='X' || board[0][2] == 'O' ))
    {
        return false;
    }

    return true;//returning true if no winning condition found

}
void inputBoard(char board[SIZE][SIZE] )//takes input from player , and checks if anyone wins or draw and loops the game
{
    int cnt = 0;
    char currentPlayer = 'X';
    while(gameContinue(board)) //while no one wins 
    {
        if(cnt==SIZE*SIZE)
        {
            break;
        }

        while(true) //loop to continue for invalid moves
        {
            int input;
            cout<<"player "<<currentPlayer<<" choose a position :";
            cin>>input;
            if(input<1 || input>9)// out of bounds input
            {
                cout<<"invalid move"<<endl;
                continue;
            }
    
            input-=1; // -1 because of 0 based indexing
            int row = input/3;
            int column = input%3;
    
            if(board[row][column] != '1'+((row)*SIZE + column)) //check if the inputy is already occupied
            {
                cout<<"position already occupied on board"<<endl;
                continue;
            }
            board[row][column] = currentPlayer;
            cnt++;
            displayBoard(board);
            if(currentPlayer == 'X') // changes x to o and o to x
            {
                currentPlayer = 'O';
            }
            else
            {
                currentPlayer = 'X';
            }
            break;
        }      
    }

    if(gameContinue(board)==false)
    {
        if(currentPlayer == 'X')
        {
            cout<<"player "<<'O'<<" wins"<<endl;
        }
        else
        {
            cout<<"player "<<'X'<<" wins"<<endl;
        }
    }

    if(cnt==SIZE*SIZE && gameContinue(board)==false)
    {
        if(currentPlayer == 'X')
        {
            cout<<"player "<<'O'<<" wins"<<endl;
        }
        else
        {
            cout<<"player "<<'X'<<" wins"<<endl;
        }
    }
    else if(cnt==SIZE*SIZE && gameContinue(board)==true)
    {
        cout<<"draw !!!!"<<endl;
    }

}
int main()
{
    int x = 0;
    char board[SIZE][SIZE];
    initializeBoard(board);
    displayBoard(board);
    inputBoard(board);
}