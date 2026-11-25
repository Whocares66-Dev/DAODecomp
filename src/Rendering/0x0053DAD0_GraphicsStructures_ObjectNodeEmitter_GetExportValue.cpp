#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/SplatObject.h"

// FUNCTION: 0x0053DAD0
void* GraphicsStructures::ObjectNodeEmitter::GetExportValue(int tag, unsigned char* isObjectLevel)
{
    if (isObjectLevel != 0) {
        *isObjectLevel = 0;
    }
    switch (tag) {
    case 6:
        return &this->params.unk14;
    case 7:
        return &this->params.unk18;
    case 8:
        return &this->params.unk0C;
    case 9:
        return &this->params.unk10;
    case 10:
        return &this->params.unk1C;
    case 11:
        return &this->params.unk20;
    case 12:
        return &this->params.unk24;
    case 13:
        return &this->params.unk28;
    case 14:
        return &this->params.unk2C;
    case 15:
        return &this->params.unk30;
    case 0x1f:
        return &this->params.unk34;
    case 16:
        return &this->params.unk3C;
    case 17:
        return &this->params.unk40;
    case 18:
        return &this->params.unk44;
    case 19:
        return &this->params.unk48;
    case 20:
        return &this->params.unk4C;
    case 21:
        return &this->params.unk38;
    case 22:
        return &this->params.unk60;
    case 23:
        return &this->params.unk64;
    case 0x1c:
        return &this->params.unk6C;
    case 0x1d:
        return &this->params.unk7C;
    case 0x1e:
        return &this->params.unk80;
    case 0x20:
        return &this->params.v90.v;
    case 0x25:
        if (this->splatObject != 0) {
            return &this->splatObject->colourMultiplier[0];
        }
        return 0;
    default:
        return ObjectNode::GetExportValue(tag, isObjectLevel);
    }
}
