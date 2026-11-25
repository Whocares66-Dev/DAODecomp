#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

// FUNCTION: 0x0053EEB0
void GraphicsStructures::ObjectNodeEmitter::LoadLiveParametersFromBlueprint()
{
    unsigned char* dst = (unsigned char*)&this->params;
    memset(dst, 0, 0xe0);
    ObjectNodeEmitterBlueprint* bp = this->emitterBlueprint;
    memcpy(&this->params.flags0, &bp->flags130, 3);
    this->params.unk68 = 0.0f;
    this->params.unk0C = bp->f178;
    this->params.unk10 = bp->unk17C;
    this->params.unk14 = bp->unk180;
    this->params.unk18 = bp->unk184;
    this->params.unk1C = bp->unk18C;
    this->params.unk20 = bp->f190;
    this->params.unk24 = bp->unk194;
    this->params.unk28 = bp->unk198;
    __m128* p3C0 = (__m128*)&this->params.v90.v;
    *p3C0 = bp->unk1B0;
    bp = this->emitterBlueprint;
    this->params.unk2C = bp->unk1A4;
    this->params.unk30 = bp->unk1A8;
    this->params.unk34 = bp->unk1AC;
    this->params.unk3C = bp->unk1C0;
    this->params.unk40 = bp->unk1C4;
    this->params.unk44 = bp->unk1C8;
    this->params.unk48 = bp->unk1CC;
    this->params.unk4C = bp->unk1D0;
    this->params.unk38 = bp->unk188;
    this->params.unk04 = bp->unk16C;
    this->params.unk08 = bp->unk170;
    this->params.unk60 = bp->unk280;
    this->params.unk64 = bp->unk284;
    int* p39C = (int*)&this->params.unk6C;
    p39C[0] = bp->unk1E4;
    p39C[1] = bp->unk1E8;
    p39C[2] = bp->unk1EC;
    p39C[3] = bp->unk1F0;
    bp = this->emitterBlueprint;
    this->params.unk7C = bp->unk1F4;
    this->params.unk80 = bp->unk1F8;
    __m128* p3F0 = (__m128*)&this->params.vC0.v;
    *p3F0 = bp->unk2E0;
    bp = this->emitterBlueprint;
    this->params.vD0.v = bp->unk2D0;
}
