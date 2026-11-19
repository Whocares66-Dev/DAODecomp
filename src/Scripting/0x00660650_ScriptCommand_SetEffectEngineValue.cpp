#include <windows.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
};
}

class CDataArrays {
public:
    void SetInteger(unsigned int index, int value);
    void SetFloat(unsigned int index, float value);
    void SetObject(unsigned int index, int value);
    void SetVector(unsigned int index, Math::Vector4f* value);
};

class EngineStructure {
public:
    virtual void Release(int deleting);
};

class CVirtualMachine {
public:
    int StackPushEngineStructure(int a, EngineStructure* b);
    int StackPopInteger(unsigned int* value);
    int StackPopFloat(float* value);
    int StackPopVector(Math::Vector4f* v);
    int StackPopEngineStructure(int a, EngineStructure** out);
    int StackPopObject(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SetEffectEngineValue(int, int);
};

// FUNCTION: 0x00660650
int ScriptCommand::SetEffectEngineValue(int param_1, int)
{
    EngineStructure* eng = 0;
    unsigned int index;
    int value;
    float f;
    int obj;
    Math::Vector4f vec;

    if (g_pVirtualMachine->StackPopEngineStructure(3, &eng) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    f = 0.0f;
    vec.x = 0.0f;
    vec.y = 0.0f;
    value = 0;
    vec.z = 0.0f;
    obj = -1;
    switch (param_1) {
    case 0x28f:
        if (g_pVirtualMachine->StackPopInteger((unsigned int*)&value) == 0)
            return -639;
        break;
    case 0x2f9:
        if (g_pVirtualMachine->StackPopFloat(&f) == 0)
            return -639;
        break;
    case 0x2fa:
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -639;
        break;
    case 0x2d7:
        if (g_pVirtualMachine->StackPopVector(&vec) == 0)
            return -639;
        break;
    }
    if (eng != 0) {
        CDataArrays* d = (CDataArrays*)((char*)eng + 0x54);
        switch (param_1) {
        case 0x28f:
            d->SetInteger(index, value);
            break;
        case 0x2f9:
            d->SetFloat(index, f);
            break;
        case 0x2fa:
            d->SetObject(index, obj);
            break;
        case 0x2d7:
            d->SetVector(index, &vec);
            break;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, eng) == 0)
        return -638;
    if (eng != 0)
        eng->Release(1);
    return 0;
}
