// Candidate for 0x00A62820 MovementPath::SetFailed. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MovementPath {
public:
    char pad0[0x9c];
    bool failed;
    void SetFailed(bool value, int unused);
};

// FUNCTION: 0x00A62820
void MovementPath::SetFailed(bool value, int unused)
{
    failed = value;
}
