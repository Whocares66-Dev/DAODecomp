#pragma once
// GraphicsStructures::ObjectNodeTerrainBlueprint: an ObjectNodeBlueprint plus three wide strings at +0x130.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include <string>

namespace GraphicsStructures {
class ObjectNodeTerrainBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeTerrainBlueprint();  // 0x0058C570
    virtual void GetMemoryFootprint(int* size, int* extra);  // 0x005B22A0
    virtual ObjectNode* Instantiate(char** cursor, void* auxiliary, Object* owner, Object* target, ObjectBlueprint* objectBlueprint, int* readerWord);  // 0x005B2B90
    virtual unsigned GetNodeSize();  // 0x005B1E80
    ObjectNodeTerrainBlueprint();  // 0x0058C460

    std::wstring name0;  // +0x130
    std::wstring name1;  // +0x14C
    std::wstring name2;  // +0x168
};
}
