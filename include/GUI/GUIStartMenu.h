#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"

namespace GUI
{
// Clone (0x0072E880) allocates 0xE8 bytes, including the string attribute at +0xC0.
class GUIStartMenu : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072E790
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072E880
    virtual void RegisterClass();            // override slot 2, 0x0072E7C0
    virtual ~GUIStartMenu();                 // 0x0072E6E0 (slot 4 deleting destructor 0x0072E8F0)
    virtual void Close();    // override slot 6, 0x0072E6C0
    // The secondary tables reach the deleting destructor through adjustors at
    // 0x0072E780 (+0x08), 0x0072E760 (+0x1C) and 0x0072E770 (+0x20).
    GUIStartMenu(const GUIStartMenu &other); // 0x0072E800
    GUIStartMenu();                          // 0x0072E910

    SmartData::Attribute<ECBase::ECString> data; // +0xC0
};
} // namespace GUI
