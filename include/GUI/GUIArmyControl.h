#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIArmyControl (sizeof 0xC0: Clone 0x0072B370 pushes 0xC0, the same as
// its base GUIScene).
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIArmyControl : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072B2E0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072B370
    virtual void RegisterClass();                // override slot 2, 0x0072B330
    virtual ~GUIArmyControl();                   // override slot 4, 0x0072B310
    virtual void OnShow();                       // override slot 5, 0x0072B2A0
    GUIArmyControl();                            // 0x0072B1C0
};
} // namespace GUI
typedef char GUI__GUIArmyControl_size[sizeof(GUI::GUIArmyControl) == 0xC0 ? 1 : -1];
