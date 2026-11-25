#pragma once
// GraphicsStructures::ObjectNodeClothBlueprint: an ObjectNodeBlueprint (0x130) plus three wide strings, a flag and the
// cooked cloth. Size 0x1A0: ReadClothBlueprint's operator new takes 0x1A0 (push 0x1A0 at 0x005918EF) before the
// constructor 0x005B35C0. The constructor clears +0x184 and +0x190; the destructor 0x005B3A00 deletes +0x188 (after
// its own cleanup call 0x005B3980) and +0x18C (through its virtual deleting destructor).
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include <string>
#include <stddef.h>

namespace GraphicsStructures {
class ClothDescription;
class ClothSimObject;

class ObjectNodeClothBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeClothBlueprint();  // 0x005B35C0
    virtual ~ObjectNodeClothBlueprint();  // 0x005B3AD0 (scalar deleting), body 0x005B3A00
    virtual ObjectNode* Instantiate(char** cursor, void* auxiliary, Object* owner, Object* target, ObjectBlueprint* objectBlueprint, int* readerWord);  // 0x005B36C0
    virtual unsigned GetNodeSize();  // 0x005B36B0
    void* CookClothMesh(void* meshData, void* points, void* indices);  // 0x00597B20

    std::wstring w130;  // +0x130
    std::wstring w14C;  // +0x14C
    std::wstring w168;  // +0x168
    bool b184;  // +0x184
    ClothDescription* clothDesc;  // +0x188
    ClothSimObject* sim;  // +0x18C
    int i190;  // +0x190
    char pad_0194[0xC];  // +0x194 to the end, nothing proves a field
};
}
typedef char ObjectNodeClothBlueprint_size[sizeof(GraphicsStructures::ObjectNodeClothBlueprint) == 0x1A0 ? 1 : -1];
typedef char ObjectNodeClothBlueprint_o130[offsetof(GraphicsStructures::ObjectNodeClothBlueprint, w130) == 0x130 ? 1 : -1];
typedef char ObjectNodeClothBlueprint_o184[offsetof(GraphicsStructures::ObjectNodeClothBlueprint, b184) == 0x184 ? 1 : -1];
typedef char ObjectNodeClothBlueprint_o188[offsetof(GraphicsStructures::ObjectNodeClothBlueprint, clothDesc) == 0x188 ? 1 : -1];
typedef char ObjectNodeClothBlueprint_o190[offsetof(GraphicsStructures::ObjectNodeClothBlueprint, i190) == 0x190 ? 1 : -1];
