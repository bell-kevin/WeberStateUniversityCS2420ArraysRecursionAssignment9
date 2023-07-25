# 


== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

# prompt

Arrays and Recursion
To better understand recursion using arrays. Specifically:
• How to investigate all upcoming potential paths in a data structure or algorithm
• How to take advantage of recursive unwinding to solve additional problems
Instructions:
Complete three main goals:
• Have the maze progress from start to finish
• Locate the shortest path from the start to finish (by recursively unwinding once finished is reached)
• Locate all possible paths and then all sections of the maze not accessible
General Concept:
To progress from start to finish, the overall goal is as follows:
void solveMaze(int row, int col) {
solveMaze(row+1, col); // Try down
solveMaze(row, col+1); // Try right
solveMaze(row-1, col); // Try up
solveMaze(row, col-1); // Try left
}
The above code utilizes recursion to look down all paths. However, it has numerous issues preventing it from
working, specifically: 1) nothing marks a square as visited, 2) a recursive base case to stop it from recursing, 3)
no logic to determine if it hit a wall, 4) no logic to determine if it is visiting a square previously visited, and 5)
no logic to determine if the finish square is reached.
Solving the maze:
Your first task is to support those four items listed. Items 2 and 5 are related. When an ‘F’ square is reached, that
will be your base case, where the recursion should no longer continue. Use the finished boolean to
“communicate” to other solveMaze() calls on the stack. Items 3 and 4 are similar, do not recurse deeper if a
maze wall square character or a prior visited path character is reached. Walls are character ‘O’, and previously
visited squares have a character ‘.’. When items 3 and 4 are checked and the space is indeed a blank space ‘ ’,
then write a ‘.’ character to that space.
Locate the shortest path from start to finish:
Use the findMazeVoids() function. This code will be similar to the solveMaze code() with a few differences.
Specifically, the code should not mark itself as finished, but rather explore all paths and only backtrack if it hits
a wall or a previously visited character. Also, when the unwinding has reached the starting condition (row is 1
and col is 2), then the code switches to simply iterating through all values of the array. When a space character
is found, change it to ‘V’ character.
Concluding comments:
Recursion is tricky, a single line of code can lead to dramatically different output. Plan out your code before you
write it. They can also be surprisingly compact. My solutions are under 25 lines for each function.
The printMaze() can help you debug. Tweak the millisecond value from 10 to 100 to 1000 to help you better
understand what is happening and why.
