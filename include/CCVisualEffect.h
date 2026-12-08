#pragma once

#include "CCObject.h"

class SoundEventInstance;
class VisualEffectParams;
namespace Math
{
class VectorUA4f;
}
namespace Graphics
{
class IBaseObject;
class ISceneInstance;
}

class CCVisualEffect : public CCObject
{
  public:
    explicit CCVisualEffect(unsigned int ownerId); // 0x007E9860
    virtual ~CCVisualEffect();                     // 0x007EA110

    virtual CCVisualEffect *AsVisualEffect()
    {
        return this;
    }
    virtual void AddToScene(Graphics::ISceneInstance *scene); // 0x007E9AB0
    virtual void ResetVisualState();      // 0x007E9910
    virtual void RestoreState()
    {
    }
    virtual void Update()
    {
    }
    virtual void AIUpdate(float dt); // 0x007E9B80
    virtual void SetPlotDestination(bool)
    {
    }
    virtual void SetPlotGiver(bool)
    {
    }
    virtual void SetOrientation(const Math::Vector4f *orientation); // 0x007E9A70

    void PlayPhaseAnimation(unsigned short animationId);    // 0x007E9950
    void StopPhaseAnimation(unsigned short animationId);    // 0x007E99A0
    void FadeOutPhaseAnimation(unsigned short animationId); // 0x007E99D0
    void SetPosition(const Math::Vector4f *position);       // 0x007E9A10
    int GetStopMode();                                      // 0x007E9AD0
    void SetScale(float scale);                             // 0x007E9C40
    void SetTint(const Math::VectorUA4f *tint);             // 0x007E9C70
    void UnloadModel();                                     // 0x007E9C10
    static int GetRowPriority(unsigned int rowId);          // 0x007E9CA0
    ECBase::ECString &GetImpactSoundName();                 // 0x007E9CE0
    float GetImpactSoundVolume();                           // 0x007E9D00
    float GetImpactSoundPitch();                            // 0x007E9D20
    ECBase::ECString &GetDurationSoundName();               // 0x007E9D40
    float GetDurationSoundVolume();                         // 0x007E9D60
    float GetDurationSoundPitch();                          // 0x007E9D80
    ECBase::ECString &GetCessationSoundName();              // 0x007E9DA0
    float GetCessationSoundVolume();                        // 0x007E9DC0
    float GetCessationSoundPitch();                         // 0x007E9DE0
    bool LoadModel(const ECBase::ECString &modelName, Graphics::IBaseObject *crustTarget,
                   bool crustEffect); // 0x007EA1C0
    void PlayPhaseSound(int phase);   // 0x007EA220
    bool LoadFromRow(const VisualEffectParams &params, Graphics::IBaseObject *crustTarget,
                     float size); // 0x007EA550
    bool SetPhase(int phase);     // 0x007EAB50
    int AdvancePhase();           // 0x007EAC30

    unsigned char crustBound;          // +0x440
    int phase;                         // +0x444
    int placement;                     // +0x448
    int row;                           // +0x44C
    unsigned int owner;                // +0x450
    unsigned int crustTarget;          // +0x454
    SoundEventInstance *durationSound; // +0x458
};

typedef char CCVisualEffect_size_check[sizeof(CCVisualEffect) == 0x460 ? 1 : -1];
