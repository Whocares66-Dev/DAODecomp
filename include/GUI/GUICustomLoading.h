#pragma once
// Drafted by tools/gen_headers.py for GUI::GUICustomLoading: verify and fix;
// every line is from what matched files prove. Size: 0xC0 + the one 0x28-byte
// attribute = 0xE8 (no Clone to read an allocation size from; unproven).
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>

namespace GUI
{
class GUICustomLoading : public GUI::GUIScene
{
  public:
    virtual ~GUICustomLoading(); // override slot 4, 0x00728D90
    virtual void Close();        // override slot 6, 0x007281D0
    // virtual ~GUICustomLoading();  // override slot 2 of the table at +8,
    // 0x007287B0 (not declared: secondary table) virtual ~GUICustomLoading();  //
    // override slot 1 of the table at +28, 0x00728790 (not declared: secondary
    // table) virtual ~GUICustomLoading();  // override slot 0 of the table at
    // +32, 0x007287A0 (not declared: secondary table)
    GUICustomLoading(); // 0x00728BC0

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        GUICustomLoading_data; // +0xC0
};
} // namespace GUI
typedef char GUI__GUICustomLoading_off_GUICustomLoading_data
    [offsetof(GUI::GUICustomLoading, GUICustomLoading_data) == 0xC0 ? 1 : -1];
