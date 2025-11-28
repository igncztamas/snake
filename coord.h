#ifndef coordh
#define coordh



enum class Dir
{
    up,down,left,right,forward
};

// x-y koordináta
struct Coord
{
    int x, y;

    Coord();
    Coord(int px, int py);
    //adott irányba egyel arrébb tolt koordinátát ad vissza
    Coord operator+(Dir dir) const;
    //adott iránnyal ellenkezőleg egyel arrébb tolt koordinátát ad vissza
    Coord operator-(Dir dir) const;
};


#endif