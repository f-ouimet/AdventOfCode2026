# Day 1


## Part 1

### Logic

All inputs seem to be 3 numbers, so we can store the quantity of each in an int array by indexing the id to the position. Then, we search the array in one pass while keeping track of the 3 biggest numbers in each index.
A multiplication is then done between the three indexes (IDs).

Keeping track of ties was important in this one :^)

O(n) time complexity

### Possible improvements

- Dynamic array if IDs are any length

## Part 2

Least common ID search. Inverse logic where we check for < instead of >. Need to check IDs that appear more than 0 times to avoid invalid ones.

O(n) time complexity