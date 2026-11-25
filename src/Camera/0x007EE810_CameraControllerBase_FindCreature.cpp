#include "CClientExoApp.h"
#include "CameraControllerBase.h"
class GameObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void* GetHandle();
};


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x007EE810
void* CameraControllerBase::FindCreature(unsigned int id)
{
    GameObject* obj = (GameObject *)(g_clientExoApp->GetGameObjectById(id));
    if (obj != 0) {
        return obj->GetHandle();
    }
    return 0;
}
