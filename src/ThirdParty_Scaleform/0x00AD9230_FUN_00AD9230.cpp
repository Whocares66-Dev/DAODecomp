// Candidate for 0x00AD9230 FUN_00AD9230. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GFxVertexInterface {
public:
    virtual ~GFxVertexInterface() {}
};

extern GFxVertexInterface DAT_00C3FC44;

// FUNCTION: 0x00AD9230
void FUN_00AD9230()
{
    DAT_00C3FC44.~GFxVertexInterface();
}
