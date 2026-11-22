#pragma once
#include <xmmintrin.h>
#include <new>
#include <math.h>
#include "AtmosphereConstants.h"
#include "Math/VectorUA4f.h"
#ifndef DAO_LIGHT_SCENE_DECLARED
#pragma push_macro("union")
#define union __pragma(pop_macro("union")) void* NormalizedW(float* source); static float* __cdecl NormalizedXYZ(float* out, float* v); static void* __cdecl SubHomogeneous(void* out, void* a, void* b); Vector4f& operator=(const Vector4f&); union
#endif
#include "Graphics/ISceneInstance.h"
#include "Graphics/ISceneSubManager.h"
// Isolate the older vector declaration used by this verified dependency.
#define vector LightReferenceVector
#include "Renderer/ObjectNodeLightReference.h"
#undef vector
#define vf08() GetPosition(float* out)
#define vector ObjectNodeVector
#include "GraphicsStructures/ObjectNodeLight.h"
#undef vector
#undef vf08
namespace GraphicsStructures {
class ObjectNodePointLight : public ObjectNodeLight { public: bool IsStatic() const; };
}
namespace General {
template<class T> class SafePointer { public: T* target; int unk4; T* Get(); };
}
namespace Renderer {
class LightGroup { public: int data[4]; };
class LightState {
public:
 int pad0[4]; LightGroup staticGroup,probeGroup,ambientGroup;
 int pad40[(0x200-0x40)/4]; float unk200; int pad204[3];
 int lightsStamp,layoutStamp,frameStamp; unsigned char flag21c;
 void EaseSun(float,bool); void SetSun(float*,float*);
};
class LightList {
public:
 union { int unk0[2]; struct { int score,count; }; };
 std::ObjectNodeVector<General::SafePointer<ObjectNodeLightReference> > references;
 LightList(); ~LightList();
 static bool ScoreGreater(const void*,const void*);
 void SetLimits(int,bool (*)(const void*,const void*));
 void RefreshBrightness();
 void ChooseFor(void*,float,void*,bool,int,int,int,unsigned,void*);
 int AdvanceGroupFades(void*,bool);
 void Insert(GraphicsStructures::ObjectNodePointLight*);
 void Erase(GraphicsStructures::ObjectNodePointLight*);
};
class LightSubsetLayout {
public:
 int pad0[0x1f]; union {int type; int mode;}; int pad80[13];
 unsigned levelColour[4],figureColour[4]; int padD4[3];
 union { struct {float x,y,z,w;} sunDir; struct {unsigned direction[3]; int padEC;}; };
 unsigned char occludable; int padF4[(0x4a0-0xf4)/4]; int* subsets;
};
}
namespace Graphics {
class IRenderableNode { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual IBaseObject* GetOwnerObject(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual void vf60(); virtual void vf64(); virtual Renderer::LightState* GetLightState(); virtual int GetRoomId();
};
}
struct LightSourceObject {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual int vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual LightSourceObject* vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual void vf1e();
    virtual void vf1f();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned vf29();
    int pad0[8];
    int flags24;
};

namespace Renderer {
class LightManagerDefault : public Graphics::ISceneSubManager {
public:
    virtual ~LightManagerDefault();  // slot 0, 0x004637B0
    virtual void PrepareFrame();  // override slot 1, matched, 0x00462360
    virtual void BeginUpdate(void* unused1, void* unused2);  // override slot 3, matched, 0x00462800
    virtual void OnObjectAdded(void* object);  // override slot 5, matched, 0x00464E30
    virtual void OnObjectRemoved(void* object);  // override slot 7, matched, 0x00465190
    virtual void OnObjectEvent(void* object, int kind);  // override slot 8, matched, 0x00810D30
    void MarkChanged();
    void MarkLayoutChanged();
    void NextFrame();
    void ApplyQuality();
    bool GetShadowDirection(float* out);
    void* LightSubsetOf(void* renderable);
    void SetSunOf(void* state, void* subset, float* direction, float* colour, bool atOnce);
    void BoundsOf(void* owner, void* renderable, void* state, float* outCentre, float* outRadius);
    bool GetSun(float* outDirection, float* outLevelColour, float* outFigureColour, unsigned char* outOccludable);
    void ChooseForPoint(float* place, float radius, void* state, unsigned char mask);
    void ChooseForLevel(void** pr, float* p2, float* p3, bool p4, bool p5);
    void ChooseForMoving(Graphics::IRenderableNode**,Math::Vector4f*,Math::Vector4f*,bool);
    LightManagerDefault(void* scene);
    static int pointLights, pointLightsOther, lightsOfType2, lightsOfType3;
    void ChooseLightsOf(LightSourceObject* volatile obj);
    LightList levelDynamic;  // +0xC own, 6 files [width from tsv]; also: ? levelDynamic (own, 3 files), Renderer::LightList levelDynamic (structs.csv, 1 files)
    LightList levelStatic;  // +0x24 own, 6 files [width from tsv]; also: ? levelStatic (own, 3 files), Renderer::LightList levelStatic (structs.csv, 1 files)
    LightList probes;  // +0x3C own, 5 files [width from tsv]; also: ? probes (own, 3 files), Renderer::LightList probes (structs.csv, 1 files)
    LightList ambient;  // +0x54 own, 5 files [width from tsv]; also: ? ambient (own, 3 files), Renderer::LightList ambient (structs.csv, 1 files)
    LightList figureStatic;  // +0x6C own, 5 files [width from tsv]; also: ? figureStatic (own, 3 files), Renderer::LightList figureStatic (structs.csv, 1 files)
    LightList figureDynamic;  // +0x84 own, 5 files [width from tsv]; also: LightList levelDynamic, levelStatic, probes, ambient, figureStatic, figureDynamic (own, 2 files), ? figureDynamic (own, 1 files), Renderer::LightList figureDynamic (structs.csv, 1 files)
    float unk9C;  // +0x9C own, 1 files
    float unkA0;  // +0xA0 own, 1 files
    float unkA4;  // +0xA4 own, 1 files
    float unkA8;  // +0xA8 own, 1 files
    float unkAC;  // +0xAC own, 1 files
    float unkB0;  // +0xB0 own, 1 files
    float unkB4;  // +0xB4 own, 1 files
    float unkB8;  // +0xB8 own, 1 files
    float unkBC;  // +0xBC own, 1 files
    Math::Vector4f shadowDirection;  // +0xC0 own, 3 files; also: Vec4 shadowDirection (own, 1 files)
    int lightsStamp;  // +0xD0 own, 2 files; also: volatile int lightsStamp (own, 1 files), ? lightsStamp (own, 1 files), unsigned int lightsStamp (used, 1 files)
    int layoutStamp;  // +0xD4 own, 2 files; also: volatile int layoutStamp (own, 1 files), ? layoutStamp (own, 1 files)
    int frameStamp;  // +0xD8 own, 2 files; also: volatile int frameStamp (own, 1 files), ? frameStamp (own, 1 files)
    float unkDC;  // +0xDC own, 1 files
    volatile float unkE0;  // +0xE0 own, 1 files [width from tsv]
    float unkE4;  // +0xE4 own, 1 files
    float unkE8;  // +0xE8 own, 1 files
    int unkEC;  // +0xEC own, 1 files
    Math::Vector4f sunDirection;  // +0xF0 own, 3 files
    Math::Vector4f sunColorLevel;  // +0x100 own, 3 files
    Math::Vector4f sunColorFigures;  // +0x110 own, 3 files
    bool sunOccludable;  // +0x120 own, 3 files
    bool useLightSubsets;  // +0x121 own, 1 files [width from tsv]; also: bool useLightSubsets (own, 1 files), ? useLightSubsets (used, 2 files)
    LightSubsetLayout* layout;  // +0x124 own, 2 files; also: void* layout (structs.csv, 1 files)
    char pad_0128[0x8];  // +0x128 to the end, unproven
};
}
