// Candidate for 0x005EDB10 AddInsManager::MarkAddInsXmlDirty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct AddInsFlag {
    bool v;
};

__forceinline AddInsFlag MakeAddInsFlag(bool b)
{
    AddInsFlag f;
    f.v = b;
    return f;
}

class AddInsManager {
public:
    int pad0[0xBD];
    char unk2F4;
    bool unk2F5;
    bool MarkAddInsXmlDirty();
};

// FUNCTION: 0x005EDB10
bool AddInsManager::MarkAddInsXmlDirty()
{
    return unk2F5 = true;
}
