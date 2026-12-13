#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "Gff4/StructReader.h"
#include "TlkString.h"
#include <string>
#include <stddef.h>
class LocString;
// The constructor registers each attribute by name at 0x006CCF30.
// The character folder is stored separately for save paths.
class HeroInfo : public SmartData::SmartObject
{
  public:
    HeroInfo(ECBase::ECString folder, unsigned __int64 time); // 0x006CCF30
    virtual ~HeroInfo();                                      // 0x006CBC20 (deleting destructor in slot 4 at
                                                              // 0x006CD590)
    // virtual ~HeroInfo();  // override slot 2 of the table at +8, 0x006CBD50
    // (not declared: secondary table) virtual ~HeroInfo();  // override slot 1 of
    // the table at +28, 0x006CBD60 (not declared: secondary table) virtual
    // ~HeroInfo();  // override slot 0 of the table at +32, 0x006CBD40 (not
    // declared: secondary table)

    unsigned __int64 timestamp;                          // +0x58
    SmartData::Attribute<int> level;                     // +0x60
    SmartData::Attribute<ECBase::ECString> name;         // +0x70
    ECBase::ECString characterFolder;                    // +0x98
    SmartData::Attribute<TlkString> className;           // +0xB4
    SmartData::Attribute<int> classID;                   // +0xE8
    SmartData::Attribute<TlkString> race;                // +0xF8
    SmartData::Attribute<TlkString> gender;              // +0x12C
    SmartData::Attribute<TlkString> background;          // +0x160
    SmartData::Attribute<ECBase::ECString> lastPlayed;   // +0x194
    SmartData::Attribute<ECBase::ECString> timePlayed;   // +0x1BC
    SmartData::Attribute<ECBase::ECString> screenshot;   // +0x1E4
    SmartData::Attribute<ECBase::ECString> lastLocation; // +0x20C
};
