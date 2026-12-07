#pragma once
#include <xmmintrin.h>
#include <new>
#include <math.h>
#include "AtmosphereConstants.h"
#include "Math/VectorUA4f.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ISceneSubManager.h"
#include "Graphics/IRenderableNode.h"
namespace GraphicsStructures
{
class ObjectNodePointLight;
}
namespace Renderer
{
class ObjectNodeLightReference;
}
#include "General/SafePointer.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightState.h"
#include "Renderer/LightList.h"
template <class T> class FixedArray;
namespace Renderer
{
class LightSubsetLayout
{
  public:
    int pad0[0x1f];
    union {
        int type;
        int mode;
    };
    int pad80[13];
    unsigned levelColour[4], figureColour[4];
    int padD4[3];
    union {
        struct
        {
            float x, y, z, w;
        } sunDir;
        struct
        {
            unsigned direction[3];
            int padEC;
        };
    };
    unsigned char occludable;
    int padF4[(0x4a0 - 0xf4) / 4];
    FixedArray<int> *subsets;
};
} // namespace Renderer
namespace Renderer
{
class LightManagerDefault : public Graphics::ISceneSubManager
{
  public:
    virtual ~LightManagerDefault(); // slot 0, 0x004637B0
    virtual void PrepareFrame();    // override slot 1, matched, 0x00462360
    virtual void BeginUpdate(Graphics::ISceneInstance *unused1,
                             void *unused2); // override slot 3, matched, 0x00462800
    virtual void AddObject(void *object);    // override slot 5, matched, 0x00464E30
    virtual void RemoveObject(void *object); // override slot 7, matched, 0x00465190
    virtual void OnObjectEvent(void *object,
                               int kind); // override slot 8, matched, 0x00810D30
    void MarkChanged();
    void MarkLayoutChanged();
    void NextFrame();
    void ApplyQuality();
    bool GetShadowDirection(float *out);
    FixedArray<int> *LightSubsetOf(Graphics::IRenderableNode *renderable);
    void SetSunOf(LightState *state, void *subset, float *direction, float *colour, bool atOnce);
    void BoundsOf(Graphics::IBaseObject *owner, Graphics::IRenderableNode *renderable, LightStateOwner *state,
                  float *outCentre, float *outRadius);
    bool GetSun(float *outDirection, float *outLevelColour, float *outFigureColour, unsigned char *outOccludable);
    void ChooseForPoint(float *place, float radius, LightState *state, unsigned char mask);
    void ChooseForLevel(Graphics::IRenderableNode **pr, float *p2, float *p3, bool p4, bool p5);
    void ChooseForMoving(Graphics::IRenderableNode **, Math::Vector4f *, Math::Vector4f *, bool);
    LightManagerDefault(void *scene);
    static int pointLights, pointLightsOther, lightsOfType2, lightsOfType3;
    void ChooseLightsOf(Graphics::IRenderableNode *volatile obj);
    LightList levelDynamic;         // +0xC
    LightList levelStatic;          // +0x24
    LightList probes;               // +0x3C
    LightList ambient;              // +0x54
    LightList figureStatic;         // +0x6C
    LightList figureDynamic;        // +0x84
    float unk9C;                    // +0x9C; the constructor copies +0xAC..+0xB8 here
    float unkA0;                    // +0xA0; the constructor copies +0xAC..+0xB8 here
    float unkA4;                    // +0xA4; the constructor copies +0xAC..+0xB8 here
    float unkA8;                    // +0xA8; the constructor copies +0xAC..+0xB8 here
    float unkAC;                    // +0xAC; SunQuaternion::FromDirectionZUp result in the constructor
    float unkB0;                    // +0xB0; SunQuaternion::FromDirectionZUp result in the constructor
    float unkB4;                    // +0xB4; SunQuaternion::FromDirectionZUp result in the constructor
    float unkB8;                    // +0xB8; SunQuaternion::FromDirectionZUp result in the constructor
    float unkBC;                    // +0xBC
    Math::Vector4f shadowDirection; // +0xC0
    int lightsStamp;                // +0xD0
    int layoutStamp;                // +0xD4
    int frameStamp;                 // +0xD8
    float unkDC;                    // +0xDC
    volatile float unkE0;           // +0xE0
    float unkE4;                    // +0xE4
    float unkE8;                    // +0xE8
    int unkEC;                      // +0xEC
    Math::Vector4f sunDirection;    // +0xF0
    Math::Vector4f sunColorLevel;   // +0x100
    Math::Vector4f sunColorFigures; // +0x110
    bool sunOccludable;             // +0x120
    bool useLightSubsets;           // +0x121
    LightSubsetLayout *layout;      // +0x124
    char pad_0128[0x8];             // +0x128 to the end, unproven
};
} // namespace Renderer
