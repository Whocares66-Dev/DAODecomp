// Copies live emitter flags and parameters from the blueprint.
#include <xmmintrin.h>

void* __cdecl memset(void* dst, int value, unsigned int count);
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
#pragma intrinsic(memcpy)

namespace GraphicsStructures {

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x130];
    unsigned short unk130;
    unsigned char b132;
    char pad1[0x16c - 0x133];
    int unk16C;
    int unk170;
    int pad174;
    float unk178;
    float unk17C;
    float unk180;
    float unk184;
    float unk188;
    float unk18C;
    float unk190;
    float unk194;
    float unk198;
    char pad2[0x1a4 - 0x19c];
    float unk1A4;
    float unk1A8;
    float unk1AC;
    __m128 unk1B0;
    float unk1C0;
    float unk1C4;
    float unk1C8;
    float unk1CC;
    float unk1D0;
    char pad5[0x1e4 - 0x1d4];
    int unk1E4;
    int unk1E8;
    int unk1EC;
    int unk1F0;
    float unk1F4;
    float unk1F8;
    char pad6[0x280 - 0x1fc];
    float unk280;
    float unk284;
    char pad7[0x2d0 - 0x288];
    __m128 unk2D0;
    __m128 unk2E0;
};

class ObjectNodeEmitter {
public:
    char pad0[0x310];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
    char pad1[0x330 - 0x314];
    unsigned short unk330;
    unsigned char b332;
    unsigned char b333;
    int unk334;
    int unk338;
    float unk33C;
    float unk340;
    float unk344;
    float unk348;
    float unk34C;
    float unk350;
    float unk354;
    float unk358;
    float unk35C;
    float unk360;
    float unk364;
    float unk368;
    float unk36C;
    float unk370;
    float unk374;
    float unk378;
    float unk37C;
    char pad2[0x390 - 0x380];
    float unk390;
    float unk394;
    float spawnCarry;
    float colorMultiplier[4];
    float unk3AC;
    float unk3B0;
    char pad3[0x3c0 - 0x3b4];
    __m128 unk3C0;
    char pad4[0x3f0 - 0x3d0];
    __m128 unk3F0;
    __m128 unk400;

    void LoadLiveParametersFromBlueprint();
};

}

// FUNCTION: 0x0053EEB0
void GraphicsStructures::ObjectNodeEmitter::LoadLiveParametersFromBlueprint()
{
    unsigned char* dst = (unsigned char*)&this->unk330;
    memset(dst, 0, 0xe0);
    ObjectNodeEmitterBlueprint* bp = this->emitterBlueprint;
    memcpy(&this->unk330, &bp->unk130, 3);
    this->spawnCarry = 0.0f;
    this->unk33C = bp->unk178;
    this->unk340 = bp->unk17C;
    this->unk344 = bp->unk180;
    this->unk348 = bp->unk184;
    this->unk34C = bp->unk18C;
    this->unk350 = bp->unk190;
    this->unk354 = bp->unk194;
    this->unk358 = bp->unk198;
    __m128* p3C0 = (__m128*)&this->unk3C0;
    *p3C0 = bp->unk1B0;
    bp = this->emitterBlueprint;
    this->unk35C = bp->unk1A4;
    this->unk360 = bp->unk1A8;
    this->unk364 = bp->unk1AC;
    this->unk36C = bp->unk1C0;
    this->unk370 = bp->unk1C4;
    this->unk374 = bp->unk1C8;
    this->unk378 = bp->unk1CC;
    this->unk37C = bp->unk1D0;
    this->unk368 = bp->unk188;
    this->unk334 = bp->unk16C;
    this->unk338 = bp->unk170;
    this->unk390 = bp->unk280;
    this->unk394 = bp->unk284;
    int* p39C = (int*)this->colorMultiplier;
    p39C[0] = bp->unk1E4;
    p39C[1] = bp->unk1E8;
    p39C[2] = bp->unk1EC;
    p39C[3] = bp->unk1F0;
    bp = this->emitterBlueprint;
    this->unk3AC = bp->unk1F4;
    this->unk3B0 = bp->unk1F8;
    __m128* p3F0 = (__m128*)&this->unk3F0;
    *p3F0 = bp->unk2E0;
    bp = this->emitterBlueprint;
    this->unk400 = bp->unk2D0;
}
