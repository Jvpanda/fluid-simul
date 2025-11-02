#include "CollisionGrid.h"
#include <iostream>
#include <vector>
using namespace std;

CollisionGrid::CollisionGrid(float smoothingRadius, int tableSizeArg)
    : spacing(smoothingRadius), tableSize(tableSizeArg), querySize(0) {
    querryIds.assign(tableSizeArg, 0);
}

int CollisionGrid::intCoordinate(float coordinate) {
    // Calculate int coordinates from regular coordinate
    return (int)((coordinate / spacing) );
}

int CollisionGrid::hashArrayCoordinates(int x, int y) {

    // Calculate hash Coordinates from integers
    unsigned long long hash = (x * 92837111) ^ (y * 689287499);

    // Returns a position in the table based on the table size
    return hash % tableSize;
}

void CollisionGrid::create(vector<float> &xArr, vector<float> &yArr) {
    // quantity of objects
    int size = (int)xArr.size();

    cellStart.resize(size, 0);
    cellEntries.resize(size, 0);

    // Populate the cell start array. These are the cells and they point
    // to the place where they start in the cell entry array
    for (int i = 0; i < size; i++) {
        int intX = intCoordinate(xArr[i]);
        int intY = intCoordinate(yArr[i]);
        int cellStartIndex = hashArrayCoordinates(intX, intY);
        cellStart[cellStartIndex]++;
    }

    // Calculate the partial sums, basically we populate the array in such a way
    // that each cell contains the running total of the position it will be in
    // inside of the cell entries
    int start = 0;
    for (int i = 0; i < tableSize; i++) {
        start += cellStart[i];
        cellStart[i] = start;
    }
    cellStart.push_back(start); // Guard for end of array

    // Populates cell entries
    // Goes through each particle and places it in the right place
    // Because of this, these cell entries correspond to the particle indices
    // When we query we can simply query everything and use it as if they were
    // the particle indices
    for (int i = 0; i < size; i++) {
        int intX = intCoordinate(xArr[i]);
        int intY = intCoordinate(yArr[i]);
        int cellStartIndex = hashArrayCoordinates(intX, intY);
        cellStart[cellStartIndex]--;
        cellEntries[cellStart[cellStartIndex]] = i;
    }

    // for (int i = 0; i < size; i++) {
    //     cout << cellStart[i] << ", ";
    // }
    // cout << endl << endl << endl;
    //
    // for (int i = 0; i < size; i++) {
    //     cout << cellEntries[i] << ", ";
    // }
    // cout << endl;
}

void CollisionGrid::query(const float &xCoord, const float &yCoord,
                          float maxRadius) {
    querySize = 0;
    int x0 = intCoordinate(xCoord - maxRadius);
    int y0 = intCoordinate(yCoord - maxRadius);
    int x1 = intCoordinate(xCoord + maxRadius);
    int y1 = intCoordinate(yCoord + maxRadius);
    // cout << "Base: " << xBase << " " << yBase << " | Sub: " << x0 << " " << y0
         // << " | Add: " << x1 << " " << y1 << endl;
    // cout << "\n\n\n";

    for (int xi = x0; xi <= x1; xi++) {
        for (int yi = y0; yi <= y1; yi++) {
            int hashCoord = hashArrayCoordinates(xi, yi);
            int start = cellStart[hashCoord];
            int end = cellStart[hashCoord + 1];
            // cout << "ITERATION X: " << xi << start << " " << end << endl;

            for (int i = start; i < end; i++) {
                querryIds[querySize] = cellEntries[i];
                querySize++;
            }
        }
    }
}
