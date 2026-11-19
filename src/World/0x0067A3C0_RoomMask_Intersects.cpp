struct Bits4 {
    unsigned int a, b, c, d;
};

class RoomMask {
public:
    bool Intersects(unsigned __int64* other);
    Bits4 vis;
    Bits4 own;
};

// FUNCTION: 0x0067A3C0
bool RoomMask::Intersects(unsigned __int64* other)
{
    int i = 0;
    unsigned __int64* m = (unsigned __int64*)&own;
    do {
        if (other[i] & *m) return true;
        ++m;
        ++i;
    } while (i < 2);
    return false;
}
