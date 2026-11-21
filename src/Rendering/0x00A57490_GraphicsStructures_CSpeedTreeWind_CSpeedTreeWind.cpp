#include "Graphics/IWindInstanceContainer.h"
extern float DAT_00AE7530;
extern float DAT_00B169EC;
extern float DAT_00AF7498;
extern float DAT_00AE72F8;

void* operator new(unsigned int size);
void operator delete(void* p);

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
template<class T> T ECDynArray<T>::s_default;
}

template<class T> class FixedArray {
public:
    T* items;
    unsigned int count;
    FixedArray(unsigned int n);
    ~FixedArray();
    void Resize(unsigned int n);
};

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};

namespace GraphicsStructures {
class CSpeedTreeWind : public Graphics::IWindInstanceContainer {
public:
    float maxBendAngle;
    class OscillationParameters {
    public:
        float unk0;
        float unk4;
        float unk8;
        float unkC;
        OscillationParameters();
    };
    class ClothParameters {
    public:
        char pad0[0x40];
        ClothParameters();

    };
    class WindInstance;

    float response;
    float limit;
    float unk10;
    float unk14;
    float gustDurationMin;
    float gustDurationMax;
    float gustFrequency;
    float unk24;
    float unk28;
    int windMatrixCount;
    int leafAngleCount;
    float strength;
    int pad38[2];
    Vector4f direction;
    OscillationParameters branchOscillationX;
    OscillationParameters branchOscillationY;
    OscillationParameters leafRocking;
    OscillationParameters leafRustling;
    ClothParameters clothParameters;
    FixedArray<unsigned int> windInstances;

    CSpeedTreeWind(int count);
    virtual ~CSpeedTreeWind();
    virtual void GetParam();
    virtual CSpeedTreeWind* GetWindInstance(unsigned int index);
    virtual void Advance(float time, void* cameraDirection, bool a, bool b);
    void SetNumWindMatricesAndLeafAngles(int matrices, int leafAngles);
};

class CSpeedTreeWind::WindInstance {
public:
    char pad0[0x9c];
    WindInstance(CSpeedTreeWind* owner);
};
}

// FUNCTION: 0x00A57490
GraphicsStructures::CSpeedTreeWind::CSpeedTreeWind(int count)
    : maxBendAngle(35.0f), response(0.4f), limit(0.01f), unk10(0.0f), unk14(1.0f),
      gustDurationMin(0.0f), gustDurationMax(1.0f), gustFrequency(10.0f),
      unk24(1.0f), unk28(1.0f), strength(1.0f),
      windInstances(0)
{
    unsigned int i = 0;
    SetNumWindMatricesAndLeafAngles(1, 1);
    windInstances.Resize(count);
    FixedArray<unsigned int>* arr = &windInstances;
    if ((unsigned int)count > 0) {
        do {
            WindInstance* p = new WindInstance(this);
            WindInstance** slot;
            if (i >= arr->count)
                slot = &ECBase::ECDynArray<WindInstance*>::s_default;
            else
                slot = (WindInstance**)arr->items + i;
            i = i + 1;
            *slot = p;
        } while (i < (unsigned int)count);
    }
}


