// The original translation unit of the object 0x00572500..0x00572630 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderable.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/IObjectNodeMesh.h"
#include "GraphicsStructures/Object.h"

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x00572500
GraphicsStructures::GraphicsStructuresManager *GraphicsStructures::GraphicsStructuresManager::Get()
{
    return s_instance;
}

// FUNCTION: 0x00572510
void __cdecl GraphicsStructures::GraphicsStructuresManager::Destroy()
{
    if (s_instance != 0)
    {
        delete s_instance;
        s_instance = 0;
    }
}

// From
// src/Rendering/0x00572530_GraphicsStructures_GraphicsStructuresManager_DestroyObject.cpp
// FUNCTION: 0x00572530
bool GraphicsStructures::GraphicsStructuresManager::DestroyObject(Graphics::IBaseObject *objectIface,
                                                                  Graphics::ISceneInstance *batched)
{
    if (objectIface != 0)
    {
        Graphics::IBaseObject *iface = objectIface;
        Object &obj = static_cast<Object &>(*iface);
        unsigned int flags = obj.GetFlags();
        if ((flags & 2) == 0)
        {
            if (batched == 0)
            {
                batched = g_graphics->GetCurrentScene();
            }
            batched->SetObjectDetached(objectIface, 1);
            Object::ReleaseContents(&obj);
        }
        return true;
    }
    return false;
}

// From
// src/Rendering/0x00572590_GraphicsStructures_GraphicsStructuresManager_GetObject.cpp
// FUNCTION: 0x00572590
void *GraphicsStructures::GraphicsStructuresManager::GetObject(ECBase::ECString *handle)
{
    Graphics::IBaseObject *p = FindByName(handle);
    if (p != 0)
    {
        return static_cast<Object *>(p);
    }
    return 0;
}

// From
// src/Rendering/0x005725B0_GraphicsStructures_GraphicsStructuresManager_GetRenderable.cpp
// FUNCTION: 0x005725B0
void *GraphicsStructures::GraphicsStructuresManager::GetRenderable(ECBase::ECString *handle)
{
    Graphics::IBaseObject *p = FindByName(handle);
    if (p != 0)
    {
        Object *object = static_cast<Object *>(p);
        return static_cast<Graphics::IRenderable *>(object);
    }
    return 0;
}

// FUNCTION: 0x005725D0
void GraphicsStructures::GraphicsStructuresManager::ReplaceFirstMeshNode(Graphics::IBaseObject *objectIface,
                                                                         ECBase::ECString *mesh)
{
    Graphics::IBaseObject *object = objectIface;
    IObjectNodeMesh *node = static_cast<IObjectNodeMesh *>(object->GetSingleMeshInterface());
    if (node != 0)
    {
        node->ReplaceMesh(mesh);
        object->SetFlagBits(0x200);
    }
}

// FUNCTION: 0x00572610
void GraphicsStructures::GraphicsStructuresManager::SetMaterialGlobalFlag(bool flag)
{
    Graphics::SetMaterialGlobalFlag(flag);
}

// FUNCTION: 0x00572620
unsigned char GraphicsStructures::GraphicsStructuresManager::GetMaterialGlobalFlag()
{
    return Graphics::GetMaterialGlobalFlag();
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GraphicsStructures::GraphicsStructuresManager::vf23()
{
}
