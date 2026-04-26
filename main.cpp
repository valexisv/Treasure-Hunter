/*
Name: Alexis Valdivia
Date: April 25, 2026
Goal: The goal of this assignment is to go through a maze from the starting point, 
and make it to the end point, while collecting the labeled treasure, and avoiding
blocked parts. 
*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

vector<vector<char>> fileReader(string fileName);
int CountTreasure(const vector<vector<char>>& maze);
bool solveMaze(vector<vector<char>>& maze, int row, int col, int const totalTreasure, int& collectedTreasure, vector<vector<bool>>& visited);

int main() 
{
    //read file and error if file not found
    string fileName;
    vector<vector<char>> maze = fileReader(fileName); //copied maze
    int totalTreasure = CountTreasure(maze);
    int collectedTreasure = 0;
    int row = 0;
    int col = 0;
    //visited spots, set to false if not visited and true if visited
    vector<vector<bool>> visited(maze.size(), vector<bool>(maze.at(0).size(), false));
    if (solveMaze(maze, row, col, totalTreasure, collectedTreasure, visited)){
        cout << "Congratulation! You win." << endl;
    } else {
        cout << "No valid path to exit." << endl;
    }
    return 0;
}

//fileReader, track T's
vector<vector<char>> fileReader(string fileName){
    ifstream file;
    vector<vector<char>> maze;
    string line;
    do {
        cout << "Enter filename: ";
        cin >> fileName;
        file.open(fileName);
        if (!file){
            cout << "Error: File '" << fileName << "' not found." << endl;
        }
    }while (!file.is_open());

    while (getline(file, line)){
        vector<char> row;
        stringstream ss(line);
        string position; //this reads each piece on the maze

        while (getline(ss, position, ' ')){
            row.push_back(position.at(0)); //have to do .at(0) because it is a single
        }
        maze.push_back(row);
    }
    file.close();
    return maze;
}

//tracker counter function
// using const because we are not modifying the matrix 
//pass by reference 
int CountTreasure(const vector<vector<char>>& maze){
    int treasure = 0;
    int rowSize = maze.size();
    for (int i = 0; i < rowSize; i++){
        int colSize = maze.at(i).size();
        for (int j = 0; j < colSize; j++){
            if (maze.at(i).at(j) == 'T'){
                treasure++;
            }
        }
    }
    return treasure;
}

//recursive function, solving maze
bool solveMaze(vector<vector<char>>& maze, int row, int col, int const totalTreasure, int& collectedTreasure, vector<vector<bool>>& visited){
    int mazeSize = maze.size();
    int colMazeSize = maze.at(0).size();
    //failure conditions: out of bounds(walkable positions), blocked cell == 0, visited
    if ((row < 0 || row >= mazeSize) || (col < 0 || col >= colMazeSize)){
        return false;
    }
    if (maze.at(row).at(col) == '0'){
        return false;
    }
    if (visited.at(row).at(col) == true){
        return false;
    }
    // collect treasure
    bool collected = false;
    if (maze.at(row).at(col) == 'T'){
        collectedTreasure++;
        collected = true;
    }
    //mark visited
    visited.at(row).at(col) = true;
    //print out visit: treasure: (collected / total)
    cout << "visit: " << "(" << row << "," << col << ") " << "  treasure: " << collectedTreasure << "/" << totalTreasure << endl; 
    //base case: reached the exit:
    if((row == mazeSize - 1) && col == 0){
        if (collectedTreasure == totalTreasure){
            return true;
        }
    }
    //direction up, down, left and right, recursive calls
    if (solveMaze(maze, row - 1, col, totalTreasure, collectedTreasure, visited)){
        return true;
    }
    if (solveMaze(maze, row + 1, col, totalTreasure, collectedTreasure, visited)){
        return true;
    }
    if (solveMaze(maze, row, col - 1, totalTreasure, collectedTreasure, visited)){
        return true;
    }
    if (solveMaze(maze, row, col + 1, totalTreasure, collectedTreasure, visited)){
        return true;
    }
    //Backtrack 
    visited.at(row).at(col) = false;
    if (collected){
        collectedTreasure--;
        return false;
    }
    return false;
}
   