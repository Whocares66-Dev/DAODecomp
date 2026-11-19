// Candidate for 0x00A62810 MovementPath::SetFound. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MovementPath {
public:
    char pad0[0x9d];
    bool found;
    void SetFound(bool found, int unused);
};

// FUNCTION: 0x00A62810
void MovementPath::SetFound(bool found, int unused) {
    this->found = found;
}
