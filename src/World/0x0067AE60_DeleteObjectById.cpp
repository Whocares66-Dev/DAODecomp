#include <windows.h>

class CObject {
public:
    virtual void vfunc0(int flags);
};

class CClientExoApp {
public:
    CObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0067AE60
void __stdcall DeleteObjectById(unsigned int objectId)
{
    CObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        obj->vfunc0(1);
    }
}
