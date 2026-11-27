#pragma once
// GUI::AppearanceSlider<float>: one slider of the character-creation appearance
// screen (constructor 0x00737460, sizeof 0xF0). Only the float instantiation
// exists in the exe.
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/CustomStorage.h"
#include "SmartData/ObserverNotification.h"
#include "TlkString.h"
#include <stddef.h>

namespace GUI {
template <class T> class AppearanceSlider;

template <> class AppearanceSlider<float> : public SmartData::SmartObject {
public:
  AppearanceSlider(unsigned int group, const TlkString *name, float value,
                   bool integral, float min, float max); // 0x00737460
  virtual ~AppearanceSlider();
  SmartData::Attribute<unsigned char, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr58; // +0x58 group
  SmartData::Attribute<TlkString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr68; // +0x68 name
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::CustomStorage,
                       SmartData::ObserverNotification>
      attr9c; // +0x9C value
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrb0; // +0xB0 min
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrc0; // +0xC0 max
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrd0; // +0xD0 enabled
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attre0; // +0xE0 integral
};
} // namespace GUI
typedef char GUI__AppearanceSlider_off_attr58
    [offsetof(GUI::AppearanceSlider<float>, attr58) == 0x58 ? 1 : -1];
typedef char GUI__AppearanceSlider_off_attr68
    [offsetof(GUI::AppearanceSlider<float>, attr68) == 0x68 ? 1 : -1];
typedef char GUI__AppearanceSlider_off_attr9c
    [offsetof(GUI::AppearanceSlider<float>, attr9c) == 0x9C ? 1 : -1];
typedef char GUI__AppearanceSlider_off_attre0
    [offsetof(GUI::AppearanceSlider<float>, attre0) == 0xE0 ? 1 : -1];
typedef char GUI__AppearanceSlider_size
    [sizeof(GUI::AppearanceSlider<float>) == 0xF0 ? 1 : -1];
