#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SplatObject.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
// The shared emitter declaration ends before the export fields.
class ObjectNodeEmitterExports : public ObjectNodeEmitter {
public:
    char pad320[0x33c - sizeof(ObjectNodeEmitter)];
    int unk33C;
    int unk340;
    int unk344;
    int unk348;
    int unk34C;
    int unk350;
    int unk354;
    int unk358;
    int unk35C;
    int unk360;
    int unk364;
    int unk368;
    int unk36C;
    int unk370;
    int unk374;
    int unk378;
    int unk37C;
    char pad1[0x390 - 0x380];
    int unk390;
    int unk394;
    int unk398;
    int unk39C;
    char pad2[0x3ac - 0x3a0];
    int unk3AC;
    int unk3B0;
    char pad3[0x3c0 - 0x3b4];
    int unk3C0;
    char pad4[0x4d8 - 0x3c4];
    SplatObject* splatObject;

    virtual void* GetExportValue(int tag, unsigned char* isObjectLevel);
};
}

// FUNCTION: 0x0053DAD0
void* GraphicsStructures::ObjectNodeEmitterExports::GetExportValue(int tag, unsigned char* isObjectLevel)
{
    if (isObjectLevel != 0) {
        *isObjectLevel = 0;
    }
    switch (tag) {
    case 6:
        return &this->unk344;
    case 7:
        return &this->unk348;
    case 8:
        return &this->unk33C;
    case 9:
        return &this->unk340;
    case 10:
        return &this->unk34C;
    case 11:
        return &this->unk350;
    case 12:
        return &this->unk354;
    case 13:
        return &this->unk358;
    case 14:
        return &this->unk35C;
    case 15:
        return &this->unk360;
    case 0x1f:
        return &this->unk364;
    case 16:
        return &this->unk36C;
    case 17:
        return &this->unk370;
    case 18:
        return &this->unk374;
    case 19:
        return &this->unk378;
    case 20:
        return &this->unk37C;
    case 21:
        return &this->unk368;
    case 22:
        return &this->unk390;
    case 23:
        return &this->unk394;
    case 0x1c:
        return &this->unk39C;
    case 0x1d:
        return &this->unk3AC;
    case 0x1e:
        return &this->unk3B0;
    case 0x20:
        return &this->unk3C0;
    case 0x25:
        if (this->splatObject != 0) {
            return &this->splatObject->colourMultiplier[0];
        }
        return 0;
    default:
        return this->ObjectNode::GetExportValue(tag, isObjectLevel);
    }
}
