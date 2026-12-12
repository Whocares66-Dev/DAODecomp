#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"

namespace GUI
{
// DragonAgeGUISystem allocates 0xC0 bytes at 0x00615606.
class GUILightLoading : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x007283C0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x007288E0
    virtual void RegisterClass();                // override slot 2, 0x00728530
    virtual ~GUILightLoading();                  // override slot 4, 0x007283F0
    GUILightLoading(); // 0x007280B0
};
} // namespace GUI
