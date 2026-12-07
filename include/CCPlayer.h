#pragma once
// CCPlayer: promoted from the generated draft; offsets and size asserted below
// (sizeof 0x8C).
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>
class CCCreature;
class CCObject;
class SaveGame;
class CResRef;
class ResRef;
class CCParty;
namespace Gff4
{
class BlockRef;
}

class CCPlayer : public SmartData::SmartObject
{
  public:
    virtual CCPlayer *vf14(); // new slot 5, 0x0079AF30
    virtual ~CCPlayer();      // override slot 4, 0x0069D770
    // virtual ~CCPlayer();  // override slot 2 of the table at +8, 0x0069D420
    // (not declared: secondary table) virtual ~CCPlayer();  // override slot 1 of
    // the table at +28, 0x0069D430 (not declared: secondary table) virtual
    // ~CCPlayer();  // override slot 0 of the table at +32, 0x0069D440 (not
    // declared: secondary table)
    CCPlayer(void *arg); // 0x0069D600
    CCCreature *CreateHero(unsigned int arg, Gff4::BlockRef *record,
                           int arg3);                               // 0x0069D910
    int CreateHeroFromChargen(SaveGame *saveGame, bool appearanceOnly); // 0x0069DF10
    CCParty *CreateParty(unsigned int arg);                         // 0x0069D200
    void DestroyParty();                                            // 0x0069DDA0
    int ForScript_GetPlayTime();                                    // 0x0069D340
    CCCreature *GetControlledCreature();                            // 0x0069D2E0
    unsigned int GetControlledCreatureAreaId();                     // 0x0069D320
    unsigned int LoadCreatureFromTemplate(const ResRef *templateName, CCCreature *cr, Gff4::BlockRef *gffStruct,
                                          int flag); // 0x0069D790
    int LoadFromSavegame(int arg);                   // 0x0069DBB0
    void RaiseEntryEvents(CCObject *creature);           // 0x0069DA70
    void ResetForCharGen();                          // 0x0069E120
    void ResetPlayTime();                            // 0x0069D2B0
    void SetControlled(CCObject *creature);              // 0x0069D540
    void WriteToSave();                              // 0x0069D450

    __forceinline int GetPlayerId() const
    {
        return playerId;
    }

    CCParty *party;            // +0x58
    unsigned int controlledId; // +0x5C structs.csv
    int playerId;              // +0x60
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrFloat64; // +0x64
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrBool74;    // +0x74
    int playTime;      // +0x84
    int secondsPlayed; // +0x88 (accumulated seconds played)
};
typedef char CCPlayer_off_party[offsetof(CCPlayer, party) == 0x58 ? 1 : -1];
typedef char CCPlayer_off_controlledId[offsetof(CCPlayer, controlledId) == 0x5C ? 1 : -1];
typedef char CCPlayer_off_playerId[offsetof(CCPlayer, playerId) == 0x60 ? 1 : -1];
typedef char CCPlayer_off_attrFloat64[offsetof(CCPlayer, attrFloat64) == 0x64 ? 1 : -1];
typedef char CCPlayer_off_attrBool74[offsetof(CCPlayer, attrBool74) == 0x74 ? 1 : -1];
typedef char CCPlayer_off_playTime[offsetof(CCPlayer, playTime) == 0x84 ? 1 : -1];
typedef char CCPlayer_off_secondsPlayed[offsetof(CCPlayer, secondsPlayed) == 0x88 ? 1 : -1];
typedef char CCPlayer_size[sizeof(CCPlayer) == 0x8C ? 1 : -1];
