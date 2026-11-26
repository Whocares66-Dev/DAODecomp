#include "GraphicsStructures/GraphicsStructuresManager.h"
#include <fstream>
#include "GraphicsStructures/Object.h"
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

// Isolate the incidental Object view; this file calls its static ReleaseContents helper.
#define Object SceneObjectHeaderView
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
__declspec(align(16)) struct Vec3 {
    float x, y, z, w;
};

void* CreateSphereDeviceMesh(Vec3* centre, float radius, int segments);


}

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
}

class PoolScope {
public:
    unsigned int id;
    PoolScope(unsigned int i) : id(i) { ECMemory::PushPoolId(i); }
    ~PoolScope() throw() { ECMemory::PopPoolId(id); }
};

namespace GraphicsStructures {
void __cdecl ApplyLightmapsOrTextureVariant(void* object, void* lightmaps, void* variant);


}

// From src/Rendering/0x00572590_GraphicsStructures_GraphicsStructuresManager_GetObject.cpp
// FUNCTION: 0x00572590
void * GraphicsStructures::GraphicsStructuresManager::GetObject(int handle)
{
    void* p = FindByName((void*)handle);
    if (p != 0) {
        return (char*)p - 8;
    }
    return 0;
}

// From src/Rendering/0x005725B0_GraphicsStructures_GraphicsStructuresManager_GetRenderable.cpp
// FUNCTION: 0x005725B0
void * GraphicsStructures::GraphicsStructuresManager::GetRenderable(int handle)
{
    void* p = FindByName((void*)handle);
    if (p != 0) {
        char* q = (char*)p - 8;
        if (q != 0) {
            return q + 4;
        }
    }
    return 0;
}

// From src/Rendering/0x00579300_GraphicsStructures_GraphicsStructuresManager_CloseMeshXml.cpp
// FUNCTION: 0x00579300
void GraphicsStructures::GraphicsStructuresManager::CloseMeshXml(void* stream)
{
    std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >*)stream;
    if (s != 0) {
        std::operator<<(*s, L"</ModelMeshData>");
        s->close();
        delete s;
    }
}

// From src/Rendering/0x00572530_GraphicsStructures_GraphicsStructuresManager_DestroyObject.cpp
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

// From src/Rendering/0x00573010_GraphicsStructures_GraphicsStructuresManager_GetUnitSphereDeviceMesh.cpp
// FUNCTION: 0x00573010
void* GraphicsStructures::GraphicsStructuresManager::GetUnitSphereDeviceMesh()
{
    if (unitSphereDeviceMesh == 0) {
        GraphicsStructures::Vec3 centre;
        centre.x = 0.0f;
        centre.y = 0.0f;
        centre.z = 0.0f;
        unitSphereDeviceMesh = GraphicsStructures::CreateSphereDeviceMesh(&centre, 1.0f, 8);
    }
    return unitSphereDeviceMesh;
}

// From src/Rendering/0x00573880_GraphicsStructures_GraphicsStructuresManager_ApplyLightmapToExistingModel.cpp
// FUNCTION: 0x00573880
void GraphicsStructures::GraphicsStructuresManager::ApplyLightmapToExistingModel(void* object, void* block, int a3, int pool)
{
    PoolScope scope(pool);
    GraphicsStructures::ApplyLightmapsOrTextureVariant(object, (char*)block + 0x7c, (char*)block + 0x60);
}
