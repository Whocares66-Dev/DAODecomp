// Candidate for 0x005D6B30 CClientExoApp::GetControlledCreatureArea. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CClientExoApp {
public:
    unsigned int GetControlledCreatureAreaId();
    void* GetAreaById(unsigned int id);
    void* GetControlledCreatureArea();
};

// FUNCTION: 0x005D6B30
void* CClientExoApp::GetControlledCreatureArea()
{
    return GetAreaById(GetControlledCreatureAreaId());
}
