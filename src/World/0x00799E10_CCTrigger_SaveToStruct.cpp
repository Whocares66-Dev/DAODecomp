#include <xmmintrin.h>

namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    void ResizeList(int count);
    void SetListElementVector3(unsigned int index, const float* vec3);
    int unk0;
    int unk4;
    int unk8;
};
}

__declspec(align(16)) struct Origin {
    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class CCObject {
public:
    void SaveToStruct(void* structBuilder);
};

class CCTrigger {
public:
    virtual ~CCTrigger();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0();
    virtual void vf1C4();
    virtual void vf1C8();
    virtual int vf1CC();
    virtual void vf1D0();
    virtual void vf1D4();
    virtual void vf1D8();
    virtual void vf1DC();
    virtual void vf1E0();
    virtual void OnEnter(bool controlled);
    virtual void OnExit(bool controlled);
    int pad0[(0x120 - 4) / 4];
    float field120;
    float field124;
    float field128;
    int pad1[(0x48C - 0x12C) / 4];
    int pointCount;
    __m128* points;
    void SaveToStruct(void* saveStruct);
};

// FUNCTION: 0x00799E10
void CCTrigger::SaveToStruct(void* saveStruct)
{
    ((CCObject*)this)->SaveToStruct(saveStruct);
    int value = this->vf1CC();
    ((Gff4::BlockRef*)saveStruct)->SetInt32(0x3ef0, &value);
    Gff4::BlockRef blk;
    ((Gff4::BlockRef*)saveStruct)->GetStructFieldRef(&blk, 0x3ee5);
    if (blk.unk0 != 0 && this->points != 0) {
        Origin origin;
        origin.x = this->field120;
        origin.y = this->field124;
        origin.z = this->field128;
        Gff4::BlockRef* ref = &blk;
        ref->ResizeList(this->pointCount);
        unsigned int index = 0;
        if (0 < this->pointCount) {
            do {
                Vec4 d;
                *(__m128*)&d = _mm_sub_ps(this->points[index], *(__m128*)&origin);
                ref->SetListElementVector3(index, (const float*)&d);
                index = index + 1;
            } while ((int)index < this->pointCount);
        }
    }
}
