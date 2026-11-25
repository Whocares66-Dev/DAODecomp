#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIDeath: verify and fix; every line is from what matched files prove.
// sizeof 0xF4 (structs.csv / matched files), 0 virtual slots own, 5 overrides.
#include "GUI/GUIScene.h"
#include <stddef.h>
class GUIDeath; class Helper;
namespace Messages { class ClassInfo; }

namespace GUI {
class GUIDeath : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0072E370
    virtual void* Clone();  // override slot 1, 0x0072E460
    virtual int RegisterClass();  // override slot 2, 0x0072E3A0
    virtual ~GUIDeath();  // override slot 4, 0x0072E4D0
    virtual void Close();  // override slot 6, 0x0072E250
    // virtual ~GUIDeath();  // override slot 2 of the table at +8, 0x0072E340 (not declared: secondary table)
    // virtual ~GUIDeath();  // override slot 1 of the table at +28, 0x0072E350 (not declared: secondary table)
    // virtual ~GUIDeath();  // override slot 0 of the table at +32, 0x0072E360 (not declared: secondary table)
    GUIDeath(const GUIDeath& other);  // 0x0072E3E0
    GUIDeath();  // 0x0072E4F0

    char GUIDeath_data[0x34];  // +0xC0, an SmartData::Attribute<TlkString,...> (0x34 bytes: the constructor 0x0072E4F0 builds it with 0x005DDCD0 at esi+0xC0; Clone allocates 0xF4)
};
}
typedef char GUI__GUIDeath_off_GUIDeath_data[offsetof(GUI::GUIDeath, GUIDeath_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUIDeath_size[sizeof(GUI::GUIDeath) == 0xF4 ? 1 : -1];
