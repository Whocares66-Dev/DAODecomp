#pragma once

// GraphicsStructures::ObjectNodeClothBlueprint: an ObjectNodeBlueprint (0x130)
// plus three wide strings, a flag and the cooked cloth. Size 0x1A0:
// ReadClothBlueprint's operator new takes 0x1A0 (push 0x1A0 at 0x005918EF)
// before the constructor 0x005B35C0. The constructor clears +0x184 and +0x190;
// the destructor 0x005B3A00 deletes +0x188 (after its own cleanup call
// 0x005B3980) and +0x18C (through its virtual deleting destructor).
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GraphicsStructures
{
class ClothDescription;
class MeshChunk;

class ObjectNodeClothBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsCloth() // folded return true 0x004137C0
    {
        return true;
    }
    virtual ObjectNodeClothBlueprint *GetClothBlueprint() // folded return this 0x0079AF30
    {
        return this;
    }
    ObjectNodeClothBlueprint();          // 0x005B35C0
    virtual ~ObjectNodeClothBlueprint(); // 0x005B3A00 (scalar deleting
                                         // 0x005B3AD0)
    virtual ObjectNode *Instantiate(char **cursor, unsigned int *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *graphicsDriver); // 0x005B36C0
    virtual unsigned GetNodeSize();                                            // 0x005B36B0

    ECBase::ECString meshName;        // +0x130
    ECBase::ECString materialName;    // +0x14C
    ECBase::ECString materialLibrary; // +0x168
    bool castRuntimeShadow;           // +0x184
    ClothDescription *clothDesc;      // +0x188
    MeshChunk *sim;                   // +0x18C
    Graphics::GraphicsDriver *driver; // +0x190: Instantiate 0x005B36C0 stores its driver argument and passes it to
                                      // InitNode and the children's Instantiate
    char pad_0194[0xC];               // +0x194 to the end, nothing proves a field
};
} // namespace GraphicsStructures
