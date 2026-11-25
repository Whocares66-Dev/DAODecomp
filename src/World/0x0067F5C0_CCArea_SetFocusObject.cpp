#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

#include "CCArea.h"


// FUNCTION: 0x0067F5C0
void CCArea::SetFocusObject(void* object)
{
    if (scene != 0) {
        scene->SetFocusObject((unsigned int)object);
        SelectFrameBufferEffects(object);
    }
}
