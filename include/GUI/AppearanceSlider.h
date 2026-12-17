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

// Out of line in the exe (0x00735950): the slider's constructor does not see the body.
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::Attribute(const float &) throw();

namespace GUI
{
template <class T> class AppearanceSlider;

template <> class AppearanceSlider<float> : public SmartData::SmartObject
{
  public:
    AppearanceSlider(unsigned char group, const LocString &name, float value, bool integral, float min,
                     float max); // 0x00737460
    virtual ~AppearanceSlider();
    SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr58; // +0x58 group
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr68; // +0x68 name
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                         SmartData::ObserverNotification>
        attr9c; // +0x9C value
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrb0; // +0xB0 min
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrc0; // +0xC0 max
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrd0; // +0xD0 enabled
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attre0; // +0xE0 integral
};
} // namespace GUI
