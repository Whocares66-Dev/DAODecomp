#pragma once
#include "Eclipse/IPlatform.h"

class AddInsManager;
class OnlineFeatures;

// The game application object (structs.csv EclipseGame). Only what its callers here use is declared; the fields up to
// the platform stay padding until EclipseGame's own units move onto this header.
class EclipseGame {
public:
    static EclipseGame* Get();             // 0x00401F30: mov eax,[0x00C1D0A0]
    AddInsManager* GetAddInManager();      // 0x004028F0: the AddInsManager global's address
    OnlineFeatures* GetOnlineFeatures();   // 0x00402900: the OnlineFeatures global's address
    char pad0[0xC8];
    Eclipse::IPlatform* platform;          // +0xC8 (structs.csv: the explore camera's input read, 0x007EDFF3)
};
