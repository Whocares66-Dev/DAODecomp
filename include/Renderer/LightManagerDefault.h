#pragma once
#include <xmmintrin.h>
#include <new>
#include <math.h>
#include "AtmosphereSky.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ISceneSubManager.h"
#include "Graphics/IRenderableNode.h"
#include "General/SafePointer.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightState.h"
#include "Renderer/LightList.h"

class IAreaLayout;
namespace GraphicsStructures
{
class ObjectNodePointLight;
}
namespace Renderer
{
class ObjectNodeLightReference;
}
template <class T> class FixedArray;
namespace Renderer
{
class LightManagerDefault : public Graphics::ISceneSubManager
{
  public:
    virtual ~LightManagerDefault(); // slot 0, 0x004637B0
    virtual void PrepareFrame();    // override slot 1, matched, 0x00462360
    virtual void BeginUpdate(Graphics::ISceneInstance *scene,
                             ICameraInternal *camera);                   // override slot 3, matched, 0x00462800
    virtual void AddObject(Graphics::IBaseObject *object);               // override slot 5, matched, 0x00464E30
    virtual void RemoveObject(Graphics::IBaseObject *object);            // override slot 7, matched, 0x00465190
    virtual void OnObjectEvent(Graphics::IBaseObject *object, int kind); // override slot 8, matched, 0x00810D30
    void MarkChanged();
    void MarkLayoutChanged();
    void NextFrame();
    void ApplyQuality();
    bool GetShadowDirection(float *out);
    FixedArray<int> *LightSubsetOf(Graphics::IRenderableNode *renderable);
    void SetSunOf(LightState *state, FixedArray<int> *subset, float *direction, float *colour, bool atOnce);
    void BoundsOf(Graphics::IBaseObject *owner, Graphics::IRenderableNode *renderable, LightStateOwner *state,
                  float *outCentre, float *outRadius);
    bool GetSun(float *outDirection, float *outLevelColour, float *outFigureColour, unsigned char *outOccludable);
    void ChooseForPoint(const Math::Vector4f *place, float radius, LightState *state, unsigned char mask);
    void ChooseForLevel(Graphics::IRenderableNode **pr, float *direction, float *colour, bool chooseAmbient,
                        bool useSubset);
    void ChooseForMoving(Graphics::IRenderableNode **pr, Math::Vector4f *direction, Math::Vector4f *colour,
                         bool chooseAmbient);
    LightManagerDefault(Graphics::ISceneInstance *scene);
    static int pointLights, pointLightsOther, lightsOfType2, lightsOfType3;
    void ChooseLightsOf(Graphics::IRenderableNode *obj);
    LightList levelDynamic;         // +0xC
    LightList levelStatic;          // +0x24
    LightList probes;               // +0x3C
    LightList ambient;              // +0x54
    LightList figureStatic;         // +0x6C
    LightList figureDynamic;        // +0x84
    Quaternion unk9C;               // +0x9C, copy of the rotation at +0xAC
    Quaternion unkAC;               // +0xAC, FromDirectionZUp result in 0x00464BE0
    float unkBC;                    // +0xBC
    Math::Vector4f shadowDirection; // +0xC0
    int lightsStamp;                // +0xD0
    int layoutStamp;                // +0xD4
    int frameStamp;                 // +0xD8
    float unkDC;                    // +0xDC
    Math::Vector4f unkE0;           // +0xE0, inferred. 0x00464D2C zeros xyz and leaves the fourth word alone.
    Math::Vector4f sunDirection;    // +0xF0
    Math::Vector4f sunColorLevel;   // +0x100
    Math::Vector4f sunColorFigures; // +0x110
    unsigned char sunOccludable;    // +0x120
    bool useLightSubsets;           // +0x121
    IAreaLayout *layout;            // +0x124
    char pad_0128[0x8];             // +0x128 to the end, unproven
};
} // namespace Renderer
