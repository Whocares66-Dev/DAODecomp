#pragma once
// GUI::GUIFloatyLayer: the singleton FloatyLayer::Get (0x00523880) makes, 0x50 bytes (pad0[0x50] in Get's view; the
// constructor 0x0063E400 view fills it: a Map at +0, two ints, three vectors). It owns the floaties by id and keeps the
// six GUI::FloatyPool statics (0x00C344A8 ...).
// NOTE: the library also files the GUIScene-derived layer's functions (0x00724FE0 constructor, GetClassInfo, Clone,
// RegisterClass, OnShow, scalar deleting destructors) under this name; a 0xC0-byte scene cannot be this 0x50-byte
// object, so those are a different class (name in the library to be reconciled) and are not declared here.
#include <stddef.h>
#include "GUI/FloatyPool.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include "Floaty.h"
class CCObject;
namespace GUI {
class StatsFloaty; class MessageFloaty; class IconFloaty; class ActionBarFloaty; class OffscreenIndicatorFloaty; class DebugWorldSpaceTextFloaty;
class GUIFloatyLayer {
public:
    GUIFloatyLayer();  // 0x0063E400
    unsigned int AddFloaty(CCObject* owner, int kind);  // 0x0063E530
    int AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration);  // 0x0063FAF0
    static float __stdcall CalcDistanceScale(float distance);  // 0x0063BFA0
    static float __stdcall CalcNearScale(float distance);  // 0x0063C020
    unsigned int CountFloatiesOfKind(unsigned int objectId, int type);  // 0x0063C3F0
    void* CreateFloaty(int kind);  // 0x0063E4A0
    void DisplayStatusMessage(void* text, unsigned int colour);  // 0x0063C260
    bool HasDescriptionFloaty(CCObject* owner);  // 0x0063C320
    void ReleaseFloaty(void* floatyRef);  // 0x0063CDE0
    void RemoveFloaty(unsigned int* floatyId);  // 0x0063DD00
    void ShowFloatyIcon(CCObject* owner, void* icon);  // 0x0063FCF0
    void SignalDamage(CCObject* owner);  // 0x0063FB80
    void WorldToStage(const float* worldPos, float* x, float* y, bool* onScreen);  // 0x0063C0A0
    void Update();  // 0x0063E5B0

    static FloatyPool<StatsFloaty> s_statsFloatyPool;  // 0x00C344A8, kind 1
    static FloatyPool<MessageFloaty> s_messageFloatyPool;  // kind 2
    static FloatyPool<IconFloaty> s_iconFloatyPool;  // kind 3
    static FloatyPool<ActionBarFloaty> s_actionBarFloatyPool;  // kind 4
    static FloatyPool<OffscreenIndicatorFloaty> s_offscreenIndicatorFloatyPool;  // kind 5
    static FloatyPool<DebugWorldSpaceTextFloaty> s_debugWorldSpaceTextFloatyPool;  // kind 6

    Map<unsigned int, Floaty*> floaties;  // +0x00 by floaty id (0x14 bytes, +0x14 unproven pad)
    int pad_0014;
    int stageWidth;   // +0x18 (WorldToStage tests both > 0): name inferred
    int stageHeight;  // +0x1C
    ECBase::ECDynArray<void*> unk20;  // +0x20
    ECBase::ECDynArray<float> unk30;  // +0x30
    ECBase::ECDynArray<unsigned int> unk40;  // +0x40
};
}
typedef char GUIFloatyLayer_size_0x50[sizeof(GUI::GUIFloatyLayer) == 0x50 ? 1 : -1];
typedef char GUIFloatyLayer_unk20_0x20[offsetof(GUI::GUIFloatyLayer, unk20) == 0x20 ? 1 : -1];
