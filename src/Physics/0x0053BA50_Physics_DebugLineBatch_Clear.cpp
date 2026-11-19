// Candidate for 0x0053BA50 Physics::DebugLineBatch::Clear. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class DebugLineBatch {
public:
    int pad0[0x38 / 4];
    unsigned int usedLines;
    void Clear();
};
}

// FUNCTION: 0x0053BA50
void Physics::DebugLineBatch::Clear()
{
    this->usedLines = 0;
}
