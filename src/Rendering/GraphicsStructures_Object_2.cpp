#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/Object.h"
#include "Eclipse/IGraphicsInternal.h"
#include <vector>

extern Eclipse::IGraphicsInternal* g_graphics;

namespace GraphicsStructures {

class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual ~GraphicsStructuresManager();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual Object* FindObjectByHandle(unsigned int handle);
};

}

namespace GraphicsStructures {
class CrustHookMap {
public:
    int pad0[0x14 / 4];
    void* followedObject;
};


}

namespace GraphicsStructures {

static inline ObjectNode* GetRoot(ObjectNode* node)
{
    while (node->parent)
        node = node->parent;
    return node;
}

// the element range through the vector's own checked iterators
template<class T> __forceinline T* CheckedBegin(ECBase::ECDynArray<T>& v) {
    return v.size()!=0 ? &*v.begin() : 0;
}
template<class T> __forceinline T* CheckedEnd(ECBase::ECDynArray<T>& v) {
    return v.size()!=0 ? &*(v.end()-1)+1 : 0;
}

// From src/Rendering/0x005426E0_GraphicsStructures_Object_FindRootNodeByName.cpp
// FUNCTION: 0x005426E0
GraphicsStructures::ObjectNode* GraphicsStructures::Object::FindRootNodeByName(const ECBase::ECString* name)
{
    if (rootNode != 0) {
        return rootNode->FindNodeByName(name);
    }
    return 0;
}

// From src/Rendering/0x005427B0_GraphicsStructures_Object_AttachToObjectNodeByHandle.cpp
// FUNCTION: 0x005427B0
bool GraphicsStructures::Object::AttachToObjectNodeByHandle(unsigned int handle, const ECBase::ECString* nodeName)
{
    Object* object = GraphicsStructuresManager::Get()->FindObjectByHandle(handle);
    if (object == 0) {
        return false;
    }
    ObjectNode* target = object->FindNodeByName(nodeName);
    if (target == 0) {
        return false;
    }
    return AttachToObjectNode(object, target, nodeName, 0, 0);
}

// From src/Rendering/0x00542960_GraphicsStructures_Object_SetForceUpdate.cpp
// FUNCTION: 0x00542960
void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}

// From src/Rendering/0x00543D70_GraphicsStructures_Object_SetCrustFollowedObject.cpp
// FUNCTION: 0x00543D70
void GraphicsStructures::Object::SetCrustFollowedObject(void* target)
{
    if (crustMap != 0 && target != 0)
        crustMap->followedObject = target;
}

// From src/Rendering/0x00543E70_GraphicsStructures_Object_CacheSoundMaterial.cpp
// FUNCTION: 0x00543E70
void __fastcall CacheSoundMaterial(Object* object)
{
    unsigned char material = 0;
    char* storage = reinterpret_cast<char*>(object);
    ObjectNode* node = *reinterpret_cast<ObjectNode**>(storage + 0x58);
    if (node != 0) {
        node = GetRoot(node);
        if (node->blueprint != 0)
            material = reinterpret_cast<const unsigned char*>(node->blueprint)[0x108];
        *reinterpret_cast<int*>(storage + 0x2F0) = material;
    }
}

}

// From src/Rendering/0x00546D10_GraphicsStructures_Object_RegisterBoneNode.cpp
// FUNCTION: 0x00546D10
void GraphicsStructures::Object::RegisterBoneNode(int index, ObjectNode* node)
{
    ECBase::ECString* name = reinterpret_cast<ECBase::ECString*>(node->GetName());
    if (headBaseNodeIndex == -1) {
        bool eq = name->operator==(*(const ECBase::ECString*)GetHeadBaseNodeName());
        if (eq) {
            headBaseNodeIndex = index;
            goto done;
        }
    }
    if (trackedNode == 0 && g_graphics != 0) {
        if (g_graphics->IsGameRenderingEnabled()) {
            if (name->EqualsNoCase(&s_rootBoneName)) {
                trackedNode = node;
            }
        }
    }
done:
    if (index != -1 && (unsigned)index < boneNodes.size())
        boneNodes[index] = node;
}

// From src/Rendering/0x0054BAC0_GraphicsStructures_Object_GetSnapToPointCount.cpp
// FUNCTION: 0x0054BAC0
unsigned GraphicsStructures::Object::GetSnapToPointCount()
{
    if (!snapToPointsBuilt) {
        for (ObjectNode** it=CheckedBegin(rootNode->children); it!=CheckedEnd(rootNode->children); ++it) {
            if ((*it)->GetKind()==0x10)
                reinterpret_cast<std::vector<unsigned>*>(&snapToPointNodes)->push_back(*reinterpret_cast<unsigned*>(it));
        }
        snapToPointsBuilt=true;
    }
    return reinterpret_cast<std::vector<unsigned>*>(&snapToPointNodes)->size();
}
