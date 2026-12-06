#pragma once
// GUI::GUIDeath: the death screen, sizeof 0xF4 (Clone 0x0072E460 pushes 0xF4).
// 0 virtual slots own, 5 overrides.
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIDeath : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0072E370
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072E460
    virtual void RegisterClass()             // override slot 2, 0x0072E3A0
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIDeath();  // override slot 4, 0x0072E4D0
    virtual void Close(); // override slot 6, 0x0072E250
    // virtual ~GUIDeath();  // override slot 2 of the table at +8, 0x0072E340
    // (not declared: secondary table) virtual ~GUIDeath();  // override slot 1 of
    // the table at +28, 0x0072E350 (not declared: secondary table) virtual
    // ~GUIDeath();  // override slot 0 of the table at +32, 0x0072E360 (not
    // declared: secondary table)
    GUIDeath(const GUIDeath &other); // 0x0072E3E0
    GUIDeath();                      // 0x0072E4F0

    // +0xC0 "DeathHint": the ctor builds it with Attribute<TlkString>'s
    // constructor 0x005DDCD0 at 0x0072E5C0 and registers it under L"DeathHint"
    // (0x00B19C40); Close 0x0072E250 and SETDEATHHINT 0x00660DC0 call its slot 21
    // Set.
    SmartData::Attribute<TlkString> deathHint;
};
} // namespace GUI
typedef char GUI__GUIDeath_off_deathHint[offsetof(GUI::GUIDeath, deathHint) == 0xC0 ? 1 : -1];
typedef char GUI__GUIDeath_size[sizeof(GUI::GUIDeath) == 0xF4 ? 1 : -1];
