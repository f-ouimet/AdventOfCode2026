# Day 2

## Part one

### Logic

The robot travels a `roygbvroygbv...` sequence. It starts on r and doesn't count the starting tile in the moves it has to do. So if the move is `r` then it'll have to do 5 steps to get there. We know from the input file that all chars are valid and in lowercase, so we don't need to check for that.

We can encode each letter as a position since the order is always the same, then do simple math to extract the distance between each. Repeat for every char in the file and it gives us the correct answer.

O(n) time complexity

## Part two

### Logic

Without rearranging the input file directly as to avoid fetching it all the time, we can store each letter in an inventory. Then, we simply do furthest moves if theres still a checkpoint in the budget. Details in code: partTwo function

O(n) time complexity