#pragma once
#include "dao_vc8_intrin.h"
#include "ResourceHandle.h"
#include "Math/Matrix4x4f.h"
#include "Renderer/ShaderControlBooleans.h"
#include <xutility>
namespace Renderer { class LightSlot; }
extern Renderer::LightSlot* DAT_00C1EF24;
namespace std {
template<class T> class allocator;
template<class T, class A = allocator<T> > class vector {
public:
    int proxy; T* first; T* last; T* end;
    vector(unsigned n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T&);
    void resize(unsigned);
    __forceinline unsigned size() const { return first ? last-first : 0; }
    __forceinline bool empty() const { return !first || last-first == 0; }
    __forceinline T& operator[](unsigned i) { return first[i]; }
};
template<> __forceinline Renderer::LightSlot*& vector<Renderer::LightSlot*>::operator[](unsigned i) {
    if (i < size()) { unsigned n=size(); switch((unsigned)(i < n)) { case 0: _invalid_parameter_noinfo(); break; } Renderer::LightSlot** p=first; _ReadBarrier(); return p[i]; }
    return DAT_00C1EF24;
}
}
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void* object = 0);
    void Release();
    ~SynchSafePointer() { Release(); }
    __forceinline bool IsValid() const { return target != 0; }
    __declspec(noinline) T* Get() { return (T*)target; }
    void MakeWeak();
};
}
namespace GraphicsStructures { class ObjectNodeLightProbe; }
namespace Renderer {
class LightGroup {
public:
    std::vector<LightSlot*> slots;
    LightGroup();
    ~LightGroup();
    __forceinline unsigned size() const { return slots.size(); }
    __forceinline LightSlot*& operator[](unsigned i) {
        if (size() > i) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return slots.first[i];
        }
        return DAT_00C1EF24;
    }
};
class LightState {
public:
    LightGroup dynamicGroup, staticGroup, probeGroup, ambientGroup;
    Math::Vector4f lightParams[13];
    GraphicsStructures::ObjectNodeLightProbe* currentProbe;
    Multithreading::SynchSafePointer<int> envMapHandle;
    std::vector<void*> blocks;
    int pad12c;
    float irradianceRed[16], irradianceGreen[16], irradianceBlue[16];
    char flag1f0, flag1f1;
    char pad1f2[2];
    unsigned staticRegisters, dynamicRegisters;
    int filledGeneration;
    float sunShare, unk204;
    int unk208;
    int pad20c;
    static float s_fadeRate;
    static void* s_defaultIrradiancePtr;
    LightState();
    ~LightState();
    void Reset(int value);
    void EaseSun(float target, char snap);
    void SetDefaultProbeCube();
    void Fill(void* ambient);
    void ProvideLightParams(void* node, void** outData, unsigned* outSize, void* ambient);
    void ProvideLightProbeCube(void** outData, unsigned* outSize, void* ambient);
    void SetSun(float* direction, float* colour);
    void ProvideLightProbeIrradiance(void* node, void** outData, unsigned* outSize, void* ambient);
    void SetShaderControlBooleans(ShaderControlBooleans*, bool);
    void* LightState_Complete();
};
// The complete owner adds scheduling state after the reusable light state.
class LightStateOwner : public LightState {
public:
    int lightsStamp, layoutStamp, frameStamp;
    bool useOwnerBounds;
};
}
