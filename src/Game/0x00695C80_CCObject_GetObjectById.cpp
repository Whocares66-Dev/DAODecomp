// Candidate for 0x00695C80 CCObject::GetObjectById. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CClientExoApp {
public:
    void* GetObjectById(unsigned int objectId);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    void* GetObjectById(unsigned int objectId);
};

// FUNCTION: 0x00695C80
void* CCObject::GetObjectById(unsigned int objectId)
{
    return g_clientExoApp->GetObjectById(objectId);
}
