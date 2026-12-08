#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIScene (sizeof 0xC0: Clone 0x0061CAF0 pushes 0xC0): one GUI movie's
// scene, registered with the GUISystem by id. Base SmartData::SmartObject; slot
// 5-7 OnShow/Close/Hide are its own, the destructor is slot 4 (0x00733C90
// deleting). The Observer table at +8 has OnNotified (0x00A55A70) in slot 0:
// the override of Messages::Observer::OnNotify.
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "Messages/ClassInfo.h"
namespace GUI
{
class GUISystem;
class GUIScene : public SmartData::SmartObject
{
  public:
    // StaticClassInfo() 0x00619AF0: three nested links after expanding
    // SmartObject's, which VC8 declines to expand further, so the scenes'
    // StaticClassInfo() call it.
    DAO_DECLARE_CLASS_INFO(SmartData::SmartObject::StaticClassInfo())
    GUIScene(const ECBase::ECString &name, const ECBase::ECString &filename, int layer, unsigned int behaviourMask,
             unsigned int movieFlags);           // 0x00A55AC0
    GUIScene(const GUIScene &other);             // 0x0061C9D0
    virtual Messages::ClassInfo *GetClassInfo(); // slot 0, 0x0061CAE0 (a jmp to StaticClassInfo)
    virtual SmartData::SmartObject *Clone();     // slot 1, 0x0061CAF0
    virtual void RegisterClass();                // slot 2, 0x0061C9B0
    virtual ~GUIScene();                         // slot 4, 0x00A559E0 (deleting 0x00733C90)
    virtual void OnShow();                       // slot 5, 0x00A55820
    virtual void Close();                        // slot 6, 0x00A55910
    virtual void Hide();                         // slot 7, 0x00A55990
    virtual void OnNotify(void *message);        // slot 0 of the Observer table at +8,
                                                 // 0x00A55A70 (GUI::GUIScene::OnNotify)
    ECBase::ECString name;                       // +0x58
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        filename;               // +0x74
    int layer;                  // +0x9C
    unsigned int behaviourMask; // +0xA0
    unsigned int movieFlags;    // +0xA4
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        cached;        // +0xA8
    GUISystem *system; // +0xB8
    bool shown;        // +0xBC
    bool hiddenKept;   // +0xBD
    char field_0xBE;   // +0xBE
    char field_0xBF;   // +0xBF
};
} // namespace GUI
