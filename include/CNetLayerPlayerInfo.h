#pragma once
#pragma push_macro("SendMessage")
#include "ECBase/ECString.h"
#pragma pop_macro("SendMessage")

class CNetLayerPlayerInfo
{
  public:
    ~CNetLayerPlayerInfo();
    void Clear();
    CNetLayerPlayerInfo();
    int inUse;                // +0x0
    ECBase::ECString name4;   // +0x4
    int language;             // +0x20
    unsigned int windowIndex; // +0x24, indexes the connection windows in GetPlayerEndpointId
    int isGameMaster;         // +0x28 (checked for target == -9 broadcast)
    int isPlayer;             // +0x2C
    ECBase::ECString str30;   // +0x30
    int serverAdmin;          // +0x4C
    int flags50;              // +0x50
    int flags54;              // +0x54
    int flags58;              // +0x58
    int flags5c;              // +0x5C
    ECBase::ECString str60;   // +0x60
    ECBase::ECString str7c;   // +0x7C
    ECBase::ECString str98;   // +0x98
    unsigned char statusB4;   // +0xB4
    char pad_00B5[0x3];       // +0xB5 unproven
    int stateB8;              // +0xB8
    ECBase::ECString strBC;   // +0xBC
    ECBase::ECString strD8;   // +0xD8
    int expansionFlagsF4;     // +0xF4
    int expansionFlagsF8;     // +0xF8
    unsigned short portFC;    // +0xFC
    char pad_00FE[0x2];       // +0xFE to the end, unproven
};
