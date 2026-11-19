// Candidate for 0x005D5CC0 CClientExoApp::GetControlledCreature. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CClientExoApp {
public:
    int GetControlledCreatureId();
    static void* __stdcall GetCreatureById(int id);
    void* GetControlledCreature();
};

// FUNCTION: 0x005D5CC0
void* CClientExoApp::GetControlledCreature()
{
    return GetCreatureById(GetControlledCreatureId());
}
