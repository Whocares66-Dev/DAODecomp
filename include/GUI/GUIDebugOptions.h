#pragma once
#include "NoWinClassMacros.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include <stddef.h>
#include "CCCreature.h"

class CCCreature;
class TestMessage;

namespace GUI
{
class GUIDebugOptions : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo();        // override slot 0, 0x0072AB50
    virtual SmartData::SmartObject *Clone();            // override slot 1, 0x0072AE90
    virtual void RegisterClass();                       // override slot 2, 0x0072ABE0
    virtual void RegisterMessageHandlers();             // override slot 3, 0x0072A9F0
    virtual ~GUIDebugOptions();                         // override slot 4, 0x0072AA00 (deleting
                                                        // 0x0072AC30)
    virtual void OnShow();                              // override slot 5, 0x0072A5C0
    virtual void Close();                               // override slot 6, 0x0072A470
    GUIDebugOptions(const GUI::GUIDebugOptions &other); // 0x0072AD50
    GUIDebugOptions();                                  // 0x0072AFC0
    void RegisterHandler_TestMessage();                 // 0x0072A970
    bool HandleMessage(const ::TestMessage &message);   // 0x00722AE0 (folded)

    SmartData::Attribute<bool> debugFlag;                                                   // +0xC0
    SmartData::Attribute<CCCreature *> reservedCreatureD0;                                  // +0xD0
    SmartData::Attribute<CCCreature *> reservedCreatureE0;                                  // +0xE0
    SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> reservedCreatureF0;  // +0xF0
    SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> reservedCreature100; // +0x100
    SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                         SmartData::IndexedPointerMemberLookup>
        reservedCreatureList110;                                                   // +0x110
    SmartData::Attribute<unsigned int> reservedObjectId12C;                        // +0x12C
    SmartData::Attribute<unsigned int> reservedObjectId13C;                        // +0x13C
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> reservedObjectRef14C; // +0x14C
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> reservedObjectRef15C; // +0x15C
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup> reservedObjectIdList16C; // +0x16C
};
} // namespace GUI
typedef char GUIDebugOptions_size_check[sizeof(GUI::GUIDebugOptions) == 0x188 ? 1 : -1];
