#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIPartyPicker: verify and fix;
// every line is from what matched files prove. sizeof 0xC4 (structs.csv /
// matched files), 0 virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIPartyPicker : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072B500
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072B600
    virtual void RegisterClass();                // override slot 2, 0x0072B570
    virtual ~GUIPartyPicker();                   // 0x0072B4B0 (slot 4 deleting destructor:
                                                 // 0x0072B530)
    virtual void OnShow();                       // override slot 5, 0x0072B5B0
    virtual void Close();                        // override slot 6, 0x0072B550
    // virtual ~GUIPartyPicker();  // override slot 2 of the table at +8,
    // 0x0072B4D0 (not declared: secondary table) virtual ~GUIPartyPicker();  //
    // override slot 1 of the table at +28, 0x0072B4E0 (not declared: secondary
    // table) virtual ~GUIPartyPicker();  // override slot 0 of the table at +32,
    // 0x0072B4F0 (not declared: secondary table)
    GUIPartyPicker(); // 0x0072B3F0
    __forceinline GUIPartyPicker(const GUIPartyPicker &other) : GUIScene(other)
    {
        wasPaused = other.wasPaused;
    }

    bool wasPaused;     // +0xC0, saved pause state
    char pad_00C1[0x3]; // +0xC1 to the end, nothing proves a field
};
} // namespace GUI
typedef char GUI__GUIPartyPicker_off_wasPaused[offsetof(GUI::GUIPartyPicker, wasPaused) == 0xC0 ? 1 : -1];
typedef char GUI__GUIPartyPicker_size[sizeof(GUI::GUIPartyPicker) == 0xC4 ? 1 : -1];
