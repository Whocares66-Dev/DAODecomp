#pragma once
// GraphicsStructures::ObjectNodeCrustBlueprint, from the exe: an ObjectNodeBlueprint whose table adds GetHookID (slot 41,
// 0x0058C5C0) and InstantiateHook (slot 42, 0x005B3180); its hook id is at +0x130.
#include "GraphicsStructures/ObjectNodeBlueprint.h"

namespace GraphicsStructures {
class ObjectNodeCrustBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeCrustBlueprint() {}                                                       // 0x0058C5D0
    virtual void GetMemoryFootprint(int* size, int* extra);                                    // 0x005B2FE0
    virtual ObjectNode* Instantiate(char** cursor, void* auxiliary, Object* owner, Object* target,
                                    ObjectBlueprint* objectBlueprint, int* readerWord);         // 0x005B3080
    virtual unsigned GetNodeSize();                                                            // 0x005B0A90
    virtual int GetTreeSize(int arg);                                                          // 0x005B2F80
    virtual int GetHookID();                                                                   // slot 41, 0x0058C5C0
    virtual ObjectNode* InstantiateHook(void** cursor, void* a2, Object* owner, Object* target, void* a5, void* a6);  // slot 42, 0x005B3180
    int hookId;  // +0x130
};
}
