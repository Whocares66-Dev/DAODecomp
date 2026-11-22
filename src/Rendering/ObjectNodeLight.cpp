#include "../../include/GraphicsStructures/ObjectNodeLight.h"

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    void* At(unsigned int index);
    unsigned char VectorContains(unsigned int* value);
};
}

// From src/Rendering/0x0053C860_GraphicsStructures_ObjectNodeLight_GetExportValue.cpp
// FUNCTION: 0x0053C860
int GraphicsStructures::ObjectNodeLight::GetExportValue(int a0, int a1)
{
    return GraphicsStructures::ObjectNode::GetExportValue(a0, a1);
}

// From src/Rendering/0x0053CAF0_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp
// FUNCTION: 0x0053CAF0
GraphicsStructures::ObjectNodeLight::ObjectNodeLight(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint)
{
    score = 0.0f;
    room = 0;
    affectDomain = 0;
    priority = false;
    canBeOccluded = false;
    version = 0;
    mmhId = -1;
}

// From src/Rendering/0x0053CC30_GraphicsStructures_ObjectNodeLight_MarkPriority.cpp
// FUNCTION: 0x0053CC30
void GraphicsStructures::ObjectNodeLight::MarkPriority()
{
    priority = true;
}

// From src/Rendering/0x0053CC50_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0053CC50
ObjectNodeLight::~ObjectNodeLight() {
}
}

// From src/Rendering/0x0053CD90_GraphicsStructures_ObjectNodeLight_Color.cpp
// FUNCTION: 0x0053CD90
void GraphicsStructures::ObjectNodeLight::Color(float* out)
{
    if (useVariationTint == 0) {
        *(int*)&out[0] = *(int*)&colorR;
        *(int*)&out[1] = *(int*)&colorG;
        *(int*)&out[2] = *(int*)&colorB;
        *(int*)&out[3] = *(int*)&colorA;
        return;
    }
    float* t = &owner->tint0;
    out[0] = colorR * t[0];
    out[1] = colorG * t[1];
    out[2] = colorB * t[2];
    out[3] = colorA * t[3];
}

// From src/Rendering/0x0053D150_GraphicsStructures_ObjectNodeLight_SetRoom.cpp
// FUNCTION: 0x0053D150
void GraphicsStructures::ObjectNodeLight::SetRoom(CRoom* r) {
 int id = -1;
 if(r) id=r->roomId;
 roomIdMember=id; room=r;
 const std::vector<ObjectNode*>& nodes=children;
 for(ObjectNode* const* it=nodes.first(); it!=nodes.last(); ++it)
  (*it)->SetRoom(r);
}

// From src/Rendering/0x0053D210_GraphicsStructures_ObjectNodeLight_PassesRoomTest.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0053D210
bool ObjectNodeLight::PassesRoomTest(int roomId)
{
    void* pvVar1;
    if (roomId != -1) {
        pvVar1 = room;
        if (pvVar1 != 0) {
            if (roomId == roomIdMember)
                return true;
            ECBase::ECDynArray<unsigned int>* list = (ECBase::ECDynArray<unsigned int>*)((char*)pvVar1 + 0xc0);
            if ((int)list->first == 0)
                return false;
            int count = ((int)list->last - (int)list->first) >> 2;
            if (count == 0)
                return false;
            if (count == 1) {
                if (*(int*)list->At(0) == -1)
                    return true;
            }
            bool contains = list->VectorContains((unsigned int*)&roomId);
            return contains;
        }
    }
    return true;
}
}
