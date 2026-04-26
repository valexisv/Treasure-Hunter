**Treasure Hunter**

I created this treasure hunter puzzle solver, where it will tell you the path to collect treasure and to reach the exit. I was able to create this by creating 3 functions, I created a filereader, an integer counter, and a recursive function. The integer counter counted the amount of treasure, with two for loops and one of them nested with conditions that would detect if it is treasure. The recursive function was the trickiest part I had to create failure conditions, check if treasure was collected, a base case, recursive calls, and lastly back track. 

My base case (condition for success) is the exit, which is a condition that is if the last row and the first column are equal to the row and column respectively. Its also, if all the treasure is collected which is the condition that collectedTreasure is equal to the totalTreasure. The edge cases, (the conditions for failure or boundaries) are the cases that are if the row or column go out of bounds, current cell is '0' which is blocked, or the spot has been visited. The recursive step that moves the search forward is the function call when each direction (up, down, left, and right are being called. If a direction is called true then it has found a true path that should "work". If all of the directions fail it returns false, which leads to the backtrack, because the path wont work. That is why it returns any collected treasure and unmarks visited. 

If I am moving up, down, left, and right, and mark every location in your path as visited, you would get stuck, in a dead end and the function would not work right. To solve this dead end situation you would need to backtrack, that is creating a condition that is after your recursive steps, so that if those conditions fail then you know it is not a path so you need to delete that step, and this reopens it for other path attempts while still preventing the current active path from revisiting it. 

If the function tries one path where it picks up some treasure, but ultimately runs into a dead end, then thats why I created a bool variable that is set to false, but if treasure is collected it is set to true, but if all the recursive functions fail then the backtrack would have a condition to subtract the collected treasure

The final path trace would look different, because you are trying different directions in a different order. So originally it was up, down, left, right, so you would go from (0,0), (1,0),(2,0) the up path would fail first every time because it is a boundary, and its been visited and then it would be down. Then depending on the rest of the maze it would change. If the order changed to, up, down, left, right, then it would be (0,0) (0,1)(0,2). It moves right to (0,1) because its not a bound, unless there is a spot that is blocked, it would be true. Already the output would be different because of the directions order. 


Picture of one of the files being read:

<img width="64" height="67" alt="Screenshot 2026-04-26 at 3 42 50 PM" src="https://github.com/user-attachments/assets/1afe7510-16d6-4728-bfa5-04e797224f05" />

Picture of the output that this specific file would produce.

<img width="329" height="320" alt="Screenshot 2026-04-26 at 3 42 42 PM" src="https://github.com/user-attachments/assets/4ba259a2-a2bf-4d1f-97d1-ee5b61161e1c" />



