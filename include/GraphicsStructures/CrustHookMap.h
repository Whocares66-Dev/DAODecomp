#pragma once
// GraphicsStructures::CrustHookMap, 0x18 bytes (structs.csv;
// Object::AddCrustNode 0x0054EA50 news it and stores it in Object +0x274): the
// crust nodes by hook id, and the object they follow.
#include "Map.h"
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures
{
class Object;
class ObjectNodeCrust;
class CrustHookMap
{
  public:
    typedef ECBase::ECDynArray<ObjectNodeCrust *> NodeList; // AddNode 0x00563450 news one per hook (0x0040D610)
    typedef Map<unsigned int, NodeList *> Hooks;
    // inline in Object::AddCrustNode 0x0054EA50 (the tree's head, then the
    // default and followedObject zeroed)
    CrustHookMap() : followedObject(0)
    {
    }
    void **FindSlot(unsigned int hookId);                       // 0x00562E00
    unsigned int GetNodeCount(unsigned int hookId);             // 0x00562E10
    bool HasSameNodeCounts(const CrustHookMap &otherMap) const; // 0x00562E50
    bool AttachObject(Object *childObject);                     // 0x00562FE0
    void DetachObject(Object *childObject);                     // 0x00563270
    void Tidy();                                                // 0x005633C0
    void AddNode(void *node);                                   // 0x00563450
    Hooks hooks;                                                // +0x00 (structs.csv: head +4, size +8, default +0x10)
    Object *followedObject;                                     // +0x14 (AttachObject 0x00563039)
};
typedef char CrustHookMap_size_check[sizeof(CrustHookMap) == 0x18 ? 1 : -1];
} // namespace GraphicsStructures
