// Isolate the incidental Object view; this file calls its static ReleaseContents helper.
#define Object SceneObjectHeaderView
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef Object
namespace Graphics {
class IObjectIface {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual unsigned int vfA0();
    virtual unsigned int vfA4();
};

class GraphicsDevice {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20();
    virtual ISceneInstance* vf24();
};
}

extern Graphics::GraphicsDevice* g_graphics;

namespace GraphicsStructures {
class Object {
public:
    static void ReleaseContents(void* obj);
};

class GraphicsStructuresManager {
public:
    bool DestroyObject(void* objectIface, int batched);
};
}

// FUNCTION: 0x00572530
bool GraphicsStructures::GraphicsStructuresManager::DestroyObject(void* objectIface, int batched)
{
    if (objectIface != 0) {
        char* obj = (char*)objectIface - 8;
        unsigned int flags = ((Graphics::IObjectIface*)(obj + 8))->vfA4();
        if ((flags & 2) == 0) {
            if (batched == 0) {
                batched = (int)g_graphics->vf24();
            }
            ((Graphics::ISceneInstance*)batched)->SetObjectDetached((Graphics::IBaseObject*)objectIface, 1);
            Object::ReleaseContents(obj);
        }
        return true;
    }
    return false;
}
