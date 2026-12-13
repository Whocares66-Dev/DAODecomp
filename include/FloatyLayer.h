#pragma once
// FloatyLayer: the 0x50-byte singleton FloatyLayer::Get (0x00523880) makes
// (push 0x50, no vftable stored); its constructor 0x0063E400 fills it: a Map at
// +0, stage dimensions and three arrays. It owns the floaties by id and keeps the six
// GUI::FloatyPool statics (0x00C344A8 ...). The library names it FloatyLayer
// (renamed from GUI::GUIFloatyLayer 2026-11-24): the RTTI class
// GUI::GUIFloatyLayer is a different, 0xC0-byte GUIScene (constructor
// 0x00724FE0).
#include "GUI/FloatyPool.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include "Floaty.h"
#include "gfx/GTypes2DF.h"
class StatsFloaty;
class MessageFloaty;
class IconFloaty;
class ActionBarFloaty;
class OffscreenIndicatorFloaty;
class DebugWorldSpaceTextFloaty;
class FloatyLayer
{
  public:
    static FloatyLayer *Get();                         // 0x00523880
    FloatyLayer();                                     // 0x0063E400
    unsigned int AddFloaty(CCObject *owner, int kind); // 0x0063E530
    int AddMessageFloaty(CCObject *object, const ECBase::ECString *text, int style, unsigned int colour,
                         float duration);                 // 0x0063FAF0
    float CalcDistanceScale(float distance);              // 0x0063BFA0
    static float __stdcall CalcNearScale(float distance); // 0x0063C020
    unsigned int CountFloatiesOfKind(CCObject *objectId,
                                     int type);                             // 0x0063C3F0
    Floaty *CreateFloaty(int kind);                                         // 0x0063E4A0
    void DisplayStatusMessage(ECBase::ECString *text, unsigned int colour); // 0x0063C260
    bool HasDescriptionFloaty(CCObject *owner);                             // 0x0063C320
    void ReleaseFloaty(Floaty **slot);                                      // 0x0063CDE0
    void RemoveFloatiesOfOwner(CCObject *owner);                            // 0x0063DD70
    void RemoveFloaty(unsigned int floatyId);                               // 0x0063DD00: the id by value (it passes
                                                                            // its argument's own address to the
                                                                            // map's find and erase as the key)
    void ShowFloatyIcon(CCObject *owner, const ECBase::ECString *icon);     // 0x0063FCF0
    void SignalDamage(CCCreature *owner);                                   // 0x0063FB80
    void WorldToStage(const Math::Vector4f &worldPos, float *x, float *y,
                      char *onScreen); // 0x0063C0A0
    void Update();                     // 0x0063E5B0

    static GUI::FloatyPool<StatsFloaty> s_statsFloatyPool;                             // 0x00C344A8, kind 1
    static GUI::FloatyPool<MessageFloaty> s_messageFloatyPool;                         // kind 2
    static GUI::FloatyPool<IconFloaty> s_iconFloatyPool;                               // kind 3
    static GUI::FloatyPool<ActionBarFloaty> s_actionBarFloatyPool;                     // kind 4
    static GUI::FloatyPool<OffscreenIndicatorFloaty> s_offscreenIndicatorFloatyPool;   // kind 5
    static GUI::FloatyPool<DebugWorldSpaceTextFloaty> s_debugWorldSpaceTextFloatyPool; // kind 6

    Map<unsigned int, Floaty *> floaties;            // +0x00 by floaty id (0x14 bytes)
    unsigned char enabled;                           // +0x14
    unsigned char hideAllFloaties;                   // +0x15
    GSize<int> stageSize;                            // +0x18 width, +0x1C height (UpdateFloatyLayerStageSizeMessage)
    ECBase::ECDynArray<unsigned int> batchUpdateIds; // +0x20
    ECBase::ECDynArray<float> batchUpdatePositionsScalesAlphas; // +0x30
    ECBase::ECDynArray<long> batchUpdateOffsets;                // +0x40
};

inline FloatyLayer *FloatyLayer::Get()
{
    static FloatyLayer *s_instance;
    if (s_instance == 0)
    {
        FloatyLayer *p = new FloatyLayer();
        s_instance = p;
    }
    return s_instance;
}
