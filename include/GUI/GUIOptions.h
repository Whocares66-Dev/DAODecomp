#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIOptions: verify and fix; every
// line is from what matched files prove. sizeof 0xC0 (structs.csv / matched
// files), 0 virtual slots own, 6 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIOptions : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072EB90
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072EC60
    virtual void RegisterClass();                // override slot 2, 0x0072EC20
    virtual ~GUIOptions();                       // override slot 4, 0x0072EBC0
    virtual void OnShow();                       // override slot 5, 0x0072EBE0
    virtual void Close();                        // override slot 6, 0x0072EC00
    // virtual ~GUIOptions();  // override slot 2 of the table at +8, 0x0072EB60
    // (not declared: secondary table) virtual ~GUIOptions();  // override slot 1
    // of the table at +28, 0x0072EB70 (not declared: secondary table) virtual
    // ~GUIOptions();  // override slot 0 of the table at +32, 0x0072EB80 (not
    // declared: secondary table)
    GUIOptions(); // 0x0072EA80
};
} // namespace GUI
typedef char GUI__GUIOptions_size[sizeof(GUI::GUIOptions) == 0xC0 ? 1 : -1];
