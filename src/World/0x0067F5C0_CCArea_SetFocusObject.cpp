#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

class CCArea {
public:
    char pad0[0x62C];
    Graphics::ISceneInstance* scene;
    void SelectFrameBufferEffects(void* source);
    void SetFocusObject(void* object);
};

// FUNCTION: 0x0067F5C0
void CCArea::SetFocusObject(void* object)
{
    if (scene != 0) {
        scene->SetFocusObject((unsigned int)object);
        SelectFrameBufferEffects(object);
    }
}
