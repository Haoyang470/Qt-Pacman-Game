enum WallState { SOLID };

#include "BoardObjectH.h"

class Wall : public BoardObject
{
private:
    ObjectColours color1;

public:
    Wall (int start_x, int start_y):BoardObject(start_x,start_y)
    {
        color1 = BLACK;
        myClass=A_WALL;
    };

    void touch ();
    //* @brief Checks if a wall object is present in this cell.
    //* @return True if this object is a wall, false otherwise.
    bool isThereAWall() const;
};
