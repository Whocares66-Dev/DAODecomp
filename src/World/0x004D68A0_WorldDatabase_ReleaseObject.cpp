// Candidate for 0x004D68A0 WorldDatabase::ReleaseObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class WorldDatabase {
public:
    void ReleaseObjectRef(int& ref);
    void ReleaseObject(int ref, int unused);
};

// FUNCTION: 0x004D68A0
void WorldDatabase::ReleaseObject(int ref, int unused)
{
    ReleaseObjectRef(ref);
}
