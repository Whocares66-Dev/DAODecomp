#pragma once
#include "NoWinClassMacros.h"
// sizeof 0x108
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"

class ShowItemExamineMessage;

namespace GUI
{
class GUIItemExamine : public GUI::GUIScene
{
  public:
    enum
    {
        SceneId = 0x3a
    };

    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00720150
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x007202B0
    virtual void RegisterClass();                // override slot 2, 0x00720350
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00720340
    virtual ~GUIItemExamine();                   // override slot 4, 0x00720320
    GUIItemExamine();                            // 0x00720460

    SmartData::Attribute<ECBase::ECString> itemToken; // +0xC0
    SmartData::Attribute<bool> rightSide;             // +0xE8
    SmartData::Attribute<bool> checkRequirements;     // +0xF8

    bool HandleMessage(const ::ShowItemExamineMessage &message);
};
} // namespace GUI
