#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "GUI/GUIScene.h"

class PopupData;
class ScriptDialogResultMessage;

namespace GUI
{
class GUIPopupLayer : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00709610
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00709A80
    virtual void RegisterClass();                // override slot 2, 0x00709B20
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00709B10
    virtual ~GUIPopupLayer();                    // override slot 4, 0x00709AF0
    GUIPopupLayer(const GUIPopupLayer &other);   // 0x00709670
    GUIPopupLayer();                             // 0x00709C30
    void ResetPopup();                           // 0x00708C70
    void SetPopupData(PopupData *popupData);     // 0x00709280

    SmartData::Attribute<ECBase::ECString> dialogBoxText;               // +0xC0
    SmartData::Attribute<int> numButtons;                               // +0xE8
    SmartData::Attribute<int> inputBox;                                 // +0xF8
    SmartData::Attribute<ECBase::ECString> inputText;                   // +0x108
    SmartData::Attribute<int> filter;                                   // +0x130
    SmartData::Attribute<int> checkbox;                                 // +0x140
    SmartData::Attribute<ECBase::ECString> checkboxText;                // +0x150
    SmartData::Attribute<ECBase::ECString> checkboxControlledAttribute; // +0x178
    SmartData::Attribute<ECBase::ECString> pickerList;                  // +0x1A0
    SmartData::Attribute<ECBase::ECString> pickerDescriptions;          // +0x1C8
    SmartData::Attribute<int> pickerDefault;                            // +0x1F0
    SmartData::Attribute<int> pickerResult;                             // +0x200
    SmartData::Attribute<ECBase::ECString> label0;                      // +0x210
    SmartData::Attribute<ECBase::ECString> callback0;                   // +0x238
    SmartData::Attribute<ECBase::ECString> label1;                      // +0x260
    SmartData::Attribute<ECBase::ECString> callback1;                   // +0x288
    SmartData::Attribute<ECBase::ECString> label2;                      // +0x2B0
    SmartData::Attribute<ECBase::ECString> callback2;                   // +0x2D8
    SmartData::Attribute<ECBase::ECString> label3;                      // +0x300
    SmartData::Attribute<ECBase::ECString> callback3;                   // +0x328
    SmartData::Attribute<int> itemSplitAmount;                          // +0x350
    SmartData::Attribute<int> itemSplitMax;                             // +0x360
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> itemStack; // +0x370

    bool HandleMessage(const ScriptDialogResultMessage &message);
};
} // namespace GUI
