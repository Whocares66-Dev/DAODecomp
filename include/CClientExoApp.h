#pragma once
// CClientExoApp: the client application object (g_clientExoApp, 0x00C327EC). The one definition of the class.
// From the exe: one base, SmartData::SmartObject at +0 (its tables are overridden in slots 0-4: GetClassInfo 0x005D94E0,
// Clone 0x005DC190, RegisterClass 0x005DC3A0, RegisterMessageHandlers 0x005DC380, destructor 0x005DB4A0);
// sizeof 0x2F0 (data/structs.csv). Members: padding until a function here proves them (tools/classview.py CClientExoApp).
#include "SmartData/SmartObject.h"

class CCObject;

class CClientExoApp : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    CCObject* GetObjectById(unsigned int id);  // 0x005D5BE0
    int GetGameMode();                         // 0x005D5E70: the game mode controller's (+0x114) mode, or -1

    char pad58[0x2F0 - 0x58];
};

extern CClientExoApp* g_clientExoApp;
