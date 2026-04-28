#include "ddat.h"

void Generator::step()
{
    // TODO: pick a random cell in the active cell list
    // TODO: choose a neighbour of it to grow into, which doesn't already exist (V flag is not set)
    // TODO: for each neighbour, if that neighbour is present, set the visited flag for ourselves within that neighbour AND set the visited flag for that neighbour within ourselves
    // TODO: if any of those neighbours or ourselves is now saturated (all V set) remove it from the active cell map
    // TODO: calculate the position of the new cell and its corners
    // TODO: evaluate the new cell for whether it is occupied
    // TODO: if the cell is occupied, compute the vertex position and create it, and add ourselves to the occupied cell map
}