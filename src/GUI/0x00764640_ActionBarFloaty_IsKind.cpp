// Candidate for 0x00764640 ActionBarFloaty::IsKind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ActionBarFloaty {
public:
    bool IsKind(int kind);
};

// FUNCTION: 0x00764640
bool ActionBarFloaty::IsKind(int kind)
{
    return kind == 4;
}
