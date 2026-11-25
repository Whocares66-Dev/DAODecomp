#include "CCObject.h"
#include "ECBase/ECDynArray.h"

// out of line in the exe: push_back 0x006F1340
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);

// the ids of the objects a scene controls (unnamed upstream)
extern ECBase::ECDynArray<unsigned int> DAT_00C33C6C;

// FUNCTION: 0x00698E50
void CCObject::SetSceneControlled(unsigned int scene)
{
    sceneControlled = (unsigned char)scene;
    if ((unsigned char)scene != 0 && (unsigned char)IsActive()) {
        scene = CGameObject_data.Get();
        int idx = DAT_00C33C6C.IndexOf(scene);
        if (idx != -1) {
            return;
        }
        DAT_00C33C6C.push_back(scene);
        return;
    }
    scene = CGameObject_data.Get();
    DAT_00C33C6C.RemoveValue(scene);
}
