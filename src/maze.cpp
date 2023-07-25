#include <string>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <cstring>

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::stoi;
using std::vector;


#if defined(_WIN32) || defined(_WIN64)
#include <conio.h>
#include <windows.h>

void gotoxy(short x, short y) {
  HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
  COORD position = { x, y };
  SetConsoleCursorPosition(hStdout, position);
}

int cls() {
  HANDLE hStdOut;

  hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

  // Fetch existing console mode so we correctly add a flag and not turn off others
  DWORD mode = 0;
  if (!GetConsoleMode(hStdOut, &mode))
  {
    return ::GetLastError();
  }

  // Hold original mode to restore on exit to be cooperative with other command-line apps.
  const DWORD originalMode = mode;
  mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;

  // Try to set the mode.
  if (!SetConsoleMode(hStdOut, mode))
  {
    return ::GetLastError();
  }

  // Write the sequence for clearing the display.
  DWORD written = 0;
  PCWSTR sequence = L"\x1b[2J";
  if (!WriteConsoleW(hStdOut, sequence, (DWORD)wcslen(sequence), &written, NULL))
  {
    // If we fail, try to restore the mode on the way out.
    SetConsoleMode(hStdOut, originalMode);
    return ::GetLastError();
  }

  // To also clear the scroll back, emit L"\x1b[3J" as well.
  // 2J only clears the visible window and 3J only clears the scroll back.

  // Restore the mode on the way out to be nice to other command-line applications.
  SetConsoleMode(hStdOut, originalMode);
  return 0;
}

#endif

template <typename T>
bool checkTestSimple(int testNum, int& correct, T whatItShouldBe, T whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {

    cout << "***Failed test " << testNum << " *** " << endl;
    //cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    //exit(1);
    return false;
  }
}


struct Coordinates {
  int x{ -1 };
  int y{ -1 };
};

const int numRows = 21;
const int numCols = 65;
char maze[numRows][numCols];
bool cTestRunning{ false };

void setMaze() {
  char theMaze[numRows][numCols] = {
  {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
  {"OS    O   O O     O   O             O         O       O     O"},
  {"OOOOO O OOO OOO OOO OOOOO OOOOOOO OOO OOOOOOOOO O O O OOO OOO"},
  {"O             O       O   O       O O     O     O O O   O   O"},
  {"O O OOOOOOO O OOO O OOOOOOOOOOOOO O OOO OOOOOOO OOOOOOO OOOOO"},
  {"O O       O O O O O     O O O       O           O           O"},
  {"OOO OOOOO O O O OOOOO O O O O OOO OOO OOOOOOO OOOOO O O OOOOO"},
  {"O       O O O O   O O O O     O     O   O O   O     O O     O"},
  {"O OOO OOO O OOO OOO OOO O O OOOOOOO OOO O OOO OOO OOOOO O O O"},
  {"O   O O   O   O O O O     O   O     O O   O   O   O     O O O"},
  {"O O O OOO O OOO O O O OOO OOO O OOOOO OOOOOOO OOOOOOO O OOO O"},
  {"O O O O   O O O         O   O O O   O O O         O O O   O O"},
  {"OOO O OOO O O OOO O OOO OOOOOOOOO OOO O OOOOOOO OOO O OOOOOOO"},
  {"O O O O   O       O   O O O O       O   O       O O O   O   O"},
  {"O O OOO OOOOOOO OOOOO OOO O OOOOOOOOO OOO OOOOO O O OOO O O O"},
  {"O   O     O O     O         O O     O       O O       O   O O"},
  {"O OOOOOOO O O OOOOOOOOOOO OOO O O O OOOOO O O OOO OOOOO OOO O"},
  {"O O O     O O O         O O     O O       O O         O O   O"},
  {"O O OOOOO O O OOOOO OOO O O OOO O O OOOOO O OOOOOOO OOOOO O O"},
  {"O     O     O O       O       O O O O     O       O   O   OFO"},
  {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
  };

  memcpy(maze, theMaze, numRows * numCols);

}

void setSolution(char solution[numRows][numCols]) {
  char theSolution[numRows][numCols] = {
{"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
{"OS####O   O O     O   O             O         O#######O     O"},
{"OOOOO#O OOO OOO OOO OOOOO OOOOOOO OOO OOOOOOOOO#O O O#OOO OOO"},
{"O    #######  O       O   O       O O     O    #O O O###O   O"},
{"O O OOOOOOO#O OOO O OOOOOOOOOOOOO O OOO OOOOOOO#OOOOOOO#OOOOO"},
{"O O       O#O O O O     O O O       O        ###O      #    O"},
{"OOO OOOOO O#O O OOOOO O O O O OOO OOO OOOOOOO#OOOOO O O#OOOOO"},
{"O       O O#O O   O O O O     O     O   O O  #O     O O#    O"},
{"O OOO OOO O#OOO OOO OOO O O OOOOOOO OOO O OOO#OOO OOOOO#O O O"},
{"O   O O   O#  O O O O     O   O     O O   O  #O   O  ###O O O"},
{"O O O OOO O#OOO O O O OOO OOO O OOOOO OOOOOOO#OOOOOOO#O OOO O"},
{"O O O O   O#O O  ###    O   O O O   O O O    ###  O O#O   O O"},
{"OOO O OOO O#O OOO#O#OOO OOOOOOOOO OOO O OOOOOOO#OOO O#OOOOOOO"},
{"O O O O   O#######O###O O O O       O   O#######O O O###O###O"},
{"O O OOO OOOOOOO OOOOO#OOO O OOOOOOOOO OOO#OOOOO O O OOO#O#O#O"},
{"O   O     O O     O  #####  O O#####O    #  O O       O###O#O"},
{"O OOOOOOO O O OOOOOOOOOOO#OOO O#O O#OOOOO#O O OOO OOOOO OOO#O"},
{"O O O     O O O         O#O#####O O#######O O         O O  #O"},
{"O O OOOOO O O OOOOO OOO O#O#OOO O O OOOOO O OOOOOOO OOOOO O#O"},
{"O     O     O O       O  ###  O O O O     O       O   O   OFO"},
{"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
  };

  memcpy(solution, theSolution, numRows * numCols);

}


void setVoids(char voids[numRows][numCols]) {
  char theVoids[numRows][numCols] = {
{"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
{"OS    O   O O     O   O             O         O       OVVVVVO"},
{"OOOOO O OOO OOO OOO OOOOO OOOOOOO OOO OOOOOOOOO O O O OOOVOOO"},
{"O             O       O   O       O O     O     O O O   OVVVO"},
{"O O OOOOOOO O OOO O OOOOOOOOOOOOO O OOO OOOOOOO OOOOOOO OOOOO"},
{"O O       O O O O O     O O O       O           O           O"},
{"OOO OOOOO O O O OOOOO O O O O OOO OOO OOOOOOO OOOOO O O OOOOO"},
{"O       O O O O   O O O O     O     O   O O   O     O O     O"},
{"O OOO OOO O OOO OOO OOO O O OOOOOOO OOO O OOO OOO OOOOO O O O"},
{"O   O O   O   O O O O     O   O     O O   O   O   O     O O O"},
{"O O O OOO O OOO O O O OOO OOO O OOOOO OOOOOOO OOOOOOO O OOO O"},
{"O O O O   O O O         O   O O OVVVO O O         O O O   O O"},
{"OOO O OOO O O OOO O OOO OOOOOOOOOVOOO O OOOOOOO OOO O OOOOOOO"},
{"O O O O   O       O   O O O OVVVVVVVO   O       O O O   O   O"},
{"O O OOO OOOOOOO OOOOO OOO O OOOOOOOOO OOO OOOOO O O OOO O O O"},
{"O   O     O O     O         O O     O       O O       O   O O"},
{"O OOOOOOO O O OOOOOOOOOOO OOO O O O OOOOO O O OOO OOOOO OOO O"},
{"O O O     O O O         O O     O O       O O         O O   O"},
{"O O OOOOO O O OOOOO OOO O O OOO O O OOOOO O OOOOOOO OOOOO O O"},
{"O     O     O O       O       O O O O     O       O   O   OFO"},
{"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
  };
  memcpy(voids, theVoids, numRows * numCols);
}


bool compareMazeWithSolution() {
  char solution[numRows][numCols];
  setSolution(solution);
  for (int row = 0; row < numRows; row++) {
    for (int col = 0; col < numCols; col++) {
      if (solution[row][col] == '#' && maze[row][col] != '#') {
        cout << "Problem at (row: " << row << ", col: " << col << "), solution wasn't found" << endl;
        return false;
      }
    }
  }
  return true;
}

bool compareMazeWithVoids() {
  char solution[numRows][numCols];
  setVoids(solution);
  for (int row = 0; row < numRows; row++) {
    for (int col = 0; col < numCols; col++) {
      if (solution[row][col] == 'V' && maze[row][col] != 'V') {
        cout << "Problem at (row: " << row << ", col: " << col << "), a void wasn't found" << endl;
        return false;
      }
    }
  }
  return true;
}

void printMaze()
{
  if (!cTestRunning) {
    // A fancy way of putting the cursor in the top left
#if defined(_WIN32) || defined(_WIN64)
    gotoxy(0, 0);
#else
    printf("\033[H\033[J");
#endif 
    for (int row = 0; row < numRows; row++)
    {
      printf("%s\n", maze[row]);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
}

void solveMaze(int row, int col, bool& finished)
{
	// TODO: Solve the maze recursively. Every time you visit an 
  // empty spot (character ' '), change it to character '.'
  // When the solution is found, highlight the path to the 
  // solution (no dead ends allowed), by changing the '.' to '#'. 
  // Note, the dead end paths will still be '.'
  // Printing note: Immediately after writing a '.' or a '#' in the maze, call printMaze(). 
  // Feel free to change the millisecond timer from 10 to something like 100 or 1000 to help
  // you debug 
   // Check if the current position is out of bounds
    if (row < 0 || row >= numRows || col < 0 || col >= numCols)
        return;

    // Get the character at the current position
    char current = maze[row][col];

    // Check if the current position is the finish
    if (current == 'F') {
        finished = true; // Set finished to true
        maze[row][col] = '#'; // Mark the current position as part of the solution path
        printMaze(); // Print the maze
        return;
    }

    // Check if the current position is not empty or start
    if (current != ' ' && current != 'S')
        return;

    // Mark the current position as visited
    maze[row][col] = '.';

    // If the solution has not been found yet, try all possible paths
    if (!finished) {
        solveMaze(row + 1, col, finished); // Try down
        solveMaze(row, col + 1, finished); // Try right
        solveMaze(row - 1, col, finished); // Try up
        solveMaze(row, col - 1, finished); // Try left
    }

    // If the solution has been found, mark the current position as part of the solution path
    if (finished) {
        maze[row][col] = '#';
    } else {
        maze[row][col] = ' '; // Otherwise, unmark the current position as visited
    }
}


void findMazeVoids(int row, int col, bool& finished)
{
	// TODO: Find all voids that aren't acessible.  
  // Do this by visting every possible path in the maze
  // Then when you have done this, iterate through all characters in maze[][], 
  // and for every ' ' character replace it with 'V'.  
  // Printing note: Immediately after writing a '.' or a 'V' in the maze, call printMaze(). 
  // Feel free to change the millisecond timer from 10 to something like 100 or 1000 to help
  // you debug 
  // Base case: check if the unwinding has reached the starting condition
    if (row == 1 && col == 2) {
        // Once the starting condition is reached, iterate through all squares in the maze
        for (int r = 1; r < numRows - 1; r++) {
            for (int c = 1; c < numCols - 1; c++) {
                // Check if the square is ' ' and not accessible (not visited during maze-solving)
                if (maze[r][c] == ' ') {
                    maze[r][c] = 'V'; // Mark the square as inaccessible by changing ' ' to 'V'
                    // Print the maze after the change
                    printMaze();
                }
            }
        }
        return;
    }

    // Check if the current square is a valid move and hasn't been visited
    if (maze[row][col] == ' ' || maze[row][col] == 'S') {
        // Mark the square as visited by changing ' ' to '.'
        maze[row][col] = '.';
        // Print the maze after the change
        printMaze();

        // Recursively try all possible paths
        findMazeVoids(row + 1, col, finished); // Try down
        findMazeVoids(row, col + 1, finished); // Try right
        findMazeVoids(row - 1, col, finished); // Try up
        findMazeVoids(row, col - 1, finished); // Try left
    }
}


//This helps with testing, do not modify.
bool testSolveMaze() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testSolveMaze Tests--------" << endl;

  bool finished{ false };

  setMaze();
  printMaze();
  solveMaze(1, 2, finished);
  printMaze();
  bool mazeSolvedCorrectly = compareMazeWithSolution();


  //Make sure they all go in there. 
  checkTestSimple(testNum++, correct, mazeSolvedCorrectly, true); // 1

  return (testNum - 1 == correct && correct > 0);
}


//This helps with testing, do not modify.
bool findMazeVoids() {

  int testNum = 1;
  int correct = 0;
  cout << "--------findMazeVoids Tests--------" << endl;

  bool finished{ false };

  setMaze();
  printMaze();
  findMazeVoids(1, 2, finished);
  printMaze();
  bool mazeVoidsFound = compareMazeWithVoids();


  //Make sure they all go in there. 
  checkTestSimple(testNum++, correct, mazeVoidsFound, true); // 1

  return (testNum - 1 == correct && correct > 0);
}

void pressEnterToContinue() {
  cout << "Press enter to continue... " << endl;
  int c;
  while ((c = getchar()) != '\n' && c != EOF) {}
#if defined(_WIN32) || defined(_WIN64)
  cls();
#endif

}

int main(int argc, char** argv) {

  int test = 0;
  int count = 0;

  if (argc > 1) {
    test = stoi(argv[1]);
  }
  switch (test) {
  case 0:
    cout << "Preparing to run testSolveMaze()" << endl;
    cout << " --> This will visualize best without using the debugger <-- " << endl;
    pressEnterToContinue();
    if (testSolveMaze()) count++;
    cout << "Preparing to run findMazeVoids()" << endl;
    pressEnterToContinue();
    if (findMazeVoids()) count++;
    cout << "Pausing to view the output of findMazeVoids()" << endl;
    pressEnterToContinue();

    cout << "----------------" << endl;
    cout << "Passed " << count << " out of 2 group tests" << endl;
    cout << "--End of tests--" << endl;
    return count != 2;
  case 1:
    cTestRunning = true;
    return !testSolveMaze();
  case 2:
    cTestRunning = true;
    return !findMazeVoids();
  }
}
