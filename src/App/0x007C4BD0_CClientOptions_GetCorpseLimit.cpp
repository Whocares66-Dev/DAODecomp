#include "SmartData/Attribute.h"
class CClientOptions {
public:
    char pad0[0x4F0];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4F0;
    static int GetCorpseLimit();
};

extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x007C4BD0
int CClientOptions::GetCorpseLimit()
{
    int iVar2 = 0;
    int v = g_ClientOptions->attr4F0.Get();
    switch (v) {
    case 0:
        iVar2 = 5;
        break;
    case 1:
        iVar2 = 10;
        break;
    case 2:
        iVar2 = 15;
        break;
    case 3:
        iVar2 = 20;
        break;
    }
    return iVar2;
}
