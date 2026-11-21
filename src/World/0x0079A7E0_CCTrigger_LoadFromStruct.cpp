// Candidate for 0x0079A7E0 CCTrigger::LoadFromStruct.

#include <xmmintrin.h>

namespace Gff4 {
class BlockRef {
public:
    int pad[3];
    unsigned int GetListCount();
    void* GetStructFieldRef(BlockRef* outBlockRef, unsigned int fieldId);
    void* GetListElementVector3(__m128* out, unsigned int index);
};
}

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class Vector3 {
public:
    Vector3();
    float x;
    float y;
    float z;
    float w;
};

class CCObject {
public:
    virtual ~CCObject();
    void LoadFromStruct(void* gff4Struct);
};

class CCTrigger : public CCObject {
public:
    virtual void vf04();
    int pad0[(0x120 - 4) / 4];
    float field120;
    float field124;
    float field128;
    int pad1[(0x48C - 0x12C) / 4];
    int pointCount;
    Vector3* points;
    int outlineCount;
    unsigned int* outlineIndices;
    int pad2[(0x500 - 0x49C) / 4];
    int spawnHandled;
    int LoadFromStruct(void* saveStruct);
};

void operator_delete(void* p);

// FUNCTION: 0x0079A7E0
int CCTrigger::LoadFromStruct(void* saveStruct)
{
    if (*(int*)saveStruct != 0) {
        this->spawnHandled = 1;
        CCObject::LoadFromStruct(saveStruct);
        Gff4::BlockRef local;
        ((Gff4::BlockRef*)saveStruct)->GetStructFieldRef(&local, 0x3ee5);
        if (local.pad[0] != 0) {
            Vec4 tmp;
            tmp.x = this->field120;
            tmp.y = this->field124;
            tmp.z = this->field128;
            this->pointCount = local.GetListCount();
            this->outlineCount = this->pointCount;
            if (this->points != 0) {
                operator_delete(this->points);
                this->points = 0;
            }
            if (this->outlineIndices != 0) {
                operator_delete(this->outlineIndices);
                this->outlineIndices = 0;
            }
            this->points = new Vector3[this->pointCount];
            this->outlineIndices = new unsigned int[this->pointCount];
            for (int i = 0; i < this->pointCount; ++i) {
                // loop body follows
                Vec4 out;
                local.GetListElementVector3((__m128*)&out, i);
                *(__m128*)&(*(Vector3* volatile*)&this->points)[i] = _mm_add_ps(*(__m128*)&out, *(__m128*)&tmp);
                this->outlineIndices[i] = i;
            }
        }
        return 1;
    }
    this->spawnHandled = 0;
    return 0;
}

