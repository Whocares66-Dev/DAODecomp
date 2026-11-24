#include "../../include/GraphicsStructures/ObjectNodeLight.h"

// The exe calls the 4-byte element's At out of line here (0x005B74E0).
namespace ECBase { template<> void* ECDynArray<unsigned int>::At(unsigned int n); }

// CRoom (0x380 bytes, an IRoomLayout) has no header yet: its id (+0x14) and visible-room array (+0xC0, an
// IRoomLayout ECDynArray<unsigned int>) are read at their offsets.

// From src/Rendering/0x0053C860_GraphicsStructures_ObjectNodeLight_GetExportValue.cpp
// FUNCTION: 0x0053C860
void* GraphicsStructures::ObjectNodeLight::GetExportValue(int id, unsigned char* type)
{
    return GraphicsStructures::ObjectNode::GetExportValue(id, type);
}

// From src/Rendering/0x0053CAF0_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp
// FUNCTION: 0x0053CAF0
GraphicsStructures::ObjectNodeLight::ObjectNodeLight(Object* owner, ObjectNodeBlueprint* blueprint)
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
    float* t = owner->variationTint;
    out[0] = colorR * t[0];
    out[1] = colorG * t[1];
    out[2] = colorB * t[2];
    out[3] = colorA * t[3];
}

// From src/Rendering/0x0053D150_GraphicsStructures_ObjectNodeLight_SetRoom.cpp
// FUNCTION: 0x0053D150
void GraphicsStructures::ObjectNodeLight::SetRoom(void* roomArg) {
 CRoom* r = (CRoom*)roomArg;
 int id = -1;
 if(r) id=*(int*)((char*)r + 0x14);
 roomId=id; room=r;
 const ECBase::ECDynArray<ObjectNode*>& nodes = children;
 ObjectNode* const* it = nodes.GetData();
 ObjectNode* const* const last = nodes.size() ? &*(nodes.end() - 1) + 1 : 0;
 for(; it!=last; ++it)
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
            if (roomId == this->roomId)
                return true;
            ECBase::ECDynArray<unsigned int>& list = *(ECBase::ECDynArray<unsigned int>*)((char*)pvVar1 + 0xc0);
            unsigned int count = list.Count();
            if (count == 0)
                return false;
            if (count == 1) {
                if (*(int*)list.At(0) == -1)
                    return true;
            }
            bool contains = list.VectorContains((unsigned int&)roomId);
            return contains;
        }
    }
    return true;
}
}
