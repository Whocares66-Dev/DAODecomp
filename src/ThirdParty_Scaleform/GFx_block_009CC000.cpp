#include <math.h>

struct FUN_009CC770_this {
    float x;
    float y;
    float result;
    // Computes the 2D distance from this object's x/y to the supplied point.
    int FUN_009CC770(float* point);
};

struct GMatrix2D { void SetIdentity(); };

struct Data { int pad[3]; };
struct FUN_009CF450 { FUN_009CF450* Init(unsigned char* param); };
void __fastcall FUN_009CEB60(Data* p);
namespace GMemory { void* __stdcall Alloc(unsigned int size); void __stdcall Free(void* ptr); }
struct Owner { int pad[3]; FUN_009CF450* data; void Replace(unsigned char* param); };
// Replaces the owned Scaleform data object with a newly allocated initialized object.

// From src/ThirdParty_Scaleform/0x009CC770_FUN_009CC770.cpp
// FUNCTION: 0x009CC770
int FUN_009CC770_this::FUN_009CC770(float* point) {
    float dx = point[0] - x;
    float dy = point[1] - y;
    result = (float)sqrt(dx * dx + dy * dy);
    return result > 9.999999747378752e-05;
}

// From src/ThirdParty_Scaleform/0x009CED80_FUN_009CED80.cpp
// FUNCTION: 0x009CED80
void* __fastcall FUN_009CED80(void* self, void*) {
    int* words = (int*)self;
    words[2] = 0;
    words[3] = 0;
    ((GMatrix2D*)((char*)self + 0x10))->SetIdentity();
    *(unsigned char*)self = 0;
    *((unsigned char*)self + 1) = 2;
    words[1] = 0;
    return self;
}

// From src/ThirdParty_Scaleform/0x009CFAA0_FUN_009CFAA0.cpp
// FUNCTION: 0x009CFAA0
void Owner::Replace(unsigned char* param) {
    FUN_009CF450* old = data;
    if (old) { FUN_009CEB60((Data*)old); GMemory::Free(old); }
    FUN_009CF450* fresh = (FUN_009CF450*)GMemory::Alloc(0x28);
    data = fresh ? fresh->Init(param) : (FUN_009CF450*)0;
}
