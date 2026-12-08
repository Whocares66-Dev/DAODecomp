#pragma once
// FloatyLayer: the 0x50-byte singleton FloatyLayer::Get (0x00523880) makes
// (push 0x50, no vftable stored); its constructor 0x0063E400 fills it: a Map at
// +0, two ints, three arrays. It owns the floaties by id and keeps the six
// GUI::FloatyPool statics (0x00C344A8 ...). The library names it FloatyLayer
// (renamed from GUI::GUIFloatyLayer 2026-11-24): the RTTI class
// GUI::GUIFloatyLayer is a different, 0xC0-byte GUIScene (constructor
// 0x00724FE0).
#include <stddef.h>
#include "GUI/FloatyPool.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include "Floaty.h"
namespace ECBase { class ECString; }
class CCObject;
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
    int AddMessageFloaty(CCObject *object, ECBase::ECString *text, int style, unsigned int colour,
                         float duration);                 // 0x0063FAF0
    float CalcDistanceScale(float distance);              // 0x0063BFA0
    static float __stdcall CalcNearScale(float distance); // 0x0063C020
    unsigned int CountFloatiesOfKind(CCObject * objectId,
                                     int type);                 // 0x0063C3F0
    Floaty *CreateFloaty(int kind);                             // 0x0063E4A0
    void DisplayStatusMessage(ECBase::ECString *text, unsigned int colour); // 0x0063C260
    bool HasDescriptionFloaty(CCObject *owner);                 // 0x0063C320
    void ReleaseFloaty(void *floatyRef);                        // 0x0063CDE0
    void RemoveFloatiesOfOwner(CCObject *owner);                // 0x0063DD70
    void RemoveFloaty(unsigned int floatyId);                   // 0x0063DD00: the id by value (it passes
                                                                // its argument's own address to the
                                                                // map's find and erase as the key)
    void ShowFloatyIcon(CCObject *owner, void *icon);           // 0x0063FCF0
    void SignalDamage(CCObject *owner);                         // 0x0063FB80
    void WorldToStage(const float *worldPos, float *x, float *y,
                      bool *onScreen); // 0x0063C0A0
    void Update();                     // 0x0063E5B0

    static GUI::FloatyPool<StatsFloaty> s_statsFloatyPool;                             // 0x00C344A8, kind 1
    static GUI::FloatyPool<MessageFloaty> s_messageFloatyPool;                         // kind 2
    static GUI::FloatyPool<IconFloaty> s_iconFloatyPool;                               // kind 3
    static GUI::FloatyPool<ActionBarFloaty> s_actionBarFloatyPool;                     // kind 4
    static GUI::FloatyPool<OffscreenIndicatorFloaty> s_offscreenIndicatorFloatyPool;   // kind 5
    static GUI::FloatyPool<DebugWorldSpaceTextFloaty> s_debugWorldSpaceTextFloatyPool; // kind 6

    Map<unsigned int, Floaty *> floaties; // +0x00 by floaty id (0x14 bytes)
    unsigned char pad_0014;
    unsigned char hideAllFloaties; // +0x15 (GameModeExplore
                                   // ShowAllFloaties/HideAllFloaties)
    unsigned char pad_0016[2];
    int stageWidth;                         // +0x18 (WorldToStage tests both > 0): name inferred
    int stageHeight;                        // +0x1C
    ECBase::ECDynArray<unsigned int> batchUpdateIds; // +0x20
    ECBase::ECDynArray<float> batchUpdatePositionsScalesAlphas;        // +0x30
    ECBase::ECDynArray<long> batchUpdateOffsets;         // +0x40
};
typedef char FloatyLayer_size_0x50[sizeof(FloatyLayer) == 0x50 ? 1 : -1];
typedef char FloatyLayer_off_stageWidth[offsetof(FloatyLayer, stageWidth) == 0x18 ? 1 : -1];
typedef char FloatyLayer_off_batchUpdateIds[offsetof(FloatyLayer, batchUpdateIds) == 0x20 ? 1 : -1];
