// Candidate for 0x00750F80 CCPlaceable::GetHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCPlaceable {
public:
    int pad0[0x6c8 / 4];
    float height;
    float GetHeight(int unused) const;
};

// FUNCTION: 0x00750F80
float CCPlaceable::GetHeight(int unused) const {
    return height;
}
