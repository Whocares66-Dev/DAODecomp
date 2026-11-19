#include <windows.h>

namespace Math {
struct __declspec(align(16)) Vector4f { float x, y, z, w; };
}

struct CDataArraysData {
    void* integers;
    void* floats;
    void* flags;
    void* objects;
    void* strings;
    void* vectors;
    void* quaternions;
};

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    CDataArraysData CDataArrays_data;
    void SetVector(unsigned int index, Math::Vector4f* value);
    void SetFloat(int index, float value);
    void SetFlag(int index, int value);
    void SetInteger(int index, int value);
    void SetObject(int index, void* value);
};

class CCObject {
public:
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

struct ClipPlacementBlock {
    unsigned char placement0;
    unsigned char placement1;
    Math::Vector4f pos;
    float zero;
    float one;
    unsigned char flag;
};

class CSSubActionHandler {
public:
    static void ComputeClipPlacement(void* actor, void* clipRequest, ClipPlacementBlock* outPlacement);
};

// FUNCTION: 0x007A5FC0
int AddPlayAnimationSubAction(CCObject* self, int param_2, int param_3, int param_4, int param_5, int param_6, int* param_7)
{
    if (param_2 != 0) {
        CDataArrays* arr = new CDataArrays();
        if (param_7 != 0) {
            ClipPlacementBlock blk;
            blk.pos.x = 0.0f;
            blk.pos.y = 0.0f;
            blk.pos.z = 0.0f;
            blk.zero = 0.0f;
            blk.placement0 = 0;
            blk.one = 1.0f;
            blk.placement1 = 0;
            blk.flag = 0;
            CSSubActionHandler::ComputeClipPlacement(self, param_7, &blk);
            arr->SetFloat(1, blk.one);
            arr->SetFlag(2, blk.placement0);
            arr->SetFloat(2, blk.zero);
            arr->SetFlag(1, blk.placement1);
            arr->SetVector(1, &blk.pos);
            arr->SetObject(0, (void*)*param_7);
        }
        arr->SetFlag(3, param_4);
        arr->SetFlag(5, param_5);
        if (param_6 >= 0) {
            arr->SetFlag(5, 1);
            arr->SetInteger(6, param_6);
        }
        arr->SetInteger(0, param_2);
        self->AddSubAction(0x25, (int)arr, param_3, 0, 0);
        return 1;
    }
    return 0;
}
