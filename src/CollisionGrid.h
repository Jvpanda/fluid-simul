#pragma once
#include <vector>

class CollisionGrid {
    public:
        CollisionGrid(float smoothRadius, int tableSizeArg);
        float spacing;
        int tableSize;
        int querySize;
        std::vector<int> cellStart;
        std::vector<int> cellEntries;
        std::vector<int> querryIds;

        int intCoordinate(float coordinate);
        int hashArrayCoordinates(int x, int y);
        void create(std::vector<float> &xArr, std::vector<float> &yArr);
        void query(const float &xCoord, const float &yCoord, float radius);

    private:
};
