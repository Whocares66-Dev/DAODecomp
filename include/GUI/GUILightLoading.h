#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUILightLoading: verify and fix;
// every line is from what matched files prove. sizeof 0xC0 (structs.csv /
// matched files), 0 virtual slots own, 4 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUILightLoading : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x007283C0
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x007288E0
    virtual void RegisterClass();                // override slot 2, 0x00728530
    virtual ~GUILightLoading();                  // override slot 4, 0x007283F0
    // virtual ~GUILightLoading();  // override slot 2 of the table at +8,
    // 0x00728290 (not declared: secondary table) virtual ~GUILightLoading();  //
    // override slot 1 of the table at +28, 0x00728250 (not declared: secondary
    // table) virtual ~GUILightLoading();  // override slot 0 of the table at +32,
    // 0x00728270 (not declared: secondary table)
    GUILightLoading(); // 0x007280B0
};
} // namespace GUI
typedef char GUI__GUILightLoading_size[sizeof(GUI::GUILightLoading) == 0xC0 ? 1 : -1];
