#ifndef POINT_H
#define POINT_H

/*
-------------------------------------------------------
Represent a point in 2D space using integer coordinates.
It is used to track where the objects are on game board.

Data Members:
- int x : The x-coordinate of the point.
- int y : The y-coordinate of the point.
-------------------------------------------------------
*/
class Point
{
public:
    int x, y;

    /*
    -------------------------------------------------------
    Constructor: Point (Default)
    Objective:
    Create a point initialized at coordinates (0, 0).

    Input:
    - None

    Output:
    - A Point object with:
        x = 0
        y = 0
    -------------------------------------------------------
    */
    Point() : x(0), y(0) {}

    /*
    -------------------------------------------------------
    Constructor: Point (Parameterized)
    Objective:
    Create a point with the specified x and y values.

    Input:
    - int xVal : The x-coordinate to set.
    - int yVal : The y-coordinate to set.

    Output:
    - A Point object with:
        x = xVal
        y = yVal
    -------------------------------------------------------
    */
    Point(int xVal, int yVal) : x(xVal), y(yVal) {}

    bool operator==(const Point &o) const { return x == o.x && y == o.y; }
};

#endif
