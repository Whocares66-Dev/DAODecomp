// Candidate for 0x00694990 GetControlledCreature. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CClientExoApp {
public:
    void* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00694990
void* GetControlledCreature()
{
    return g_clientExoApp->GetControlledCreature();
}
