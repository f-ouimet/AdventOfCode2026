# Day 3

## Part One

We start by filling out a flattened grid with 1s for trees and 0s for ground. Then, we check each tree and consider it a top left corner for a square. We then check if there are any trees to the right of this one in the same row, then calculate the distance to that same row tree. The checks for the BL and BR trees are then made with that distance. If all of those coords are a tree (1) then we have a square. Repeat for all top left corners, and all trees in the same row as the TL.


## Part Two

We change the part one function as to not be restricted to non-rotated squares. We start by picking two trees, A as a left or top corner, B as another corner to the right of A. Then, using the distance vertically and horizontally we check for existing corners in the other spots to form a square. If these exist, we just found a square to add to the total.