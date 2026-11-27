#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIMap (sizeof 0xE8: DragonAgeGUISystem::DragonAgeGUISystem 0x00613B40 pushes 0xE8 before operator new,
// constructor 0x0072FA10). Derived from GUI::GUIScene (0xC0).
#include "GUI/GUIScene.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>

namespace GUI {
class GUIMap : public GUIScene {
public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo* (*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0072F380
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x0072F9A0
    virtual int RegisterClass();  // override slot 2, 0x0072F3B0
    virtual ~GUIMap();  // override slot 4, 0x0072F2D0
    virtual void OnShow();  // override slot 5, 0x0072F410
    virtual void Close();  // override slot 6

    GUIMap();  // 0x0072FA10
    GUIMap(const GUIMap& other);  // 0x0072F4F0
    void SetBrushScale(float scale);  // 0x0072F030
    void StampBrush(float* brush);  // 0x0072F040
    void BeginMaskRender(bool clear);  // 0x0072F110
    void EndMaskRender();  // 0x0072F1B0
    void ReleaseMaskResources();  // 0x0072F220

    bool maskActive;  // +0xC0
    char padC1[3];
    float brushScale;  // +0xC4
    Multithreading::SynchSafePointer<void> holder;  // +0xC8
    int unkD0;  // +0xD0
    int unkD4;  // +0xD4
    int unkD8;  // +0xD8
    int unkDC;  // +0xDC
    int unkE0;  // +0xE0
    int unkE4;  // +0xE4
};
}
typedef char GUI__GUIMap_off_maskActive[offsetof(GUI::GUIMap, maskActive) == 0xC0 ? 1 : -1];
typedef char GUI__GUIMap_off_brushScale[offsetof(GUI::GUIMap, brushScale) == 0xC4 ? 1 : -1];
typedef char GUI__GUIMap_off_holder[offsetof(GUI::GUIMap, holder) == 0xC8 ? 1 : -1];
typedef char GUI__GUIMap_size[sizeof(GUI::GUIMap) == 0xE8 ? 1 : -1];
