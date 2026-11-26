#pragma once
#include "ECBase/ECString.h"
class OfferManager;
class ContentManager;
namespace Gff4 { class BlockRef; class RootedFile; }

class OnlineFeatures {
public:
    void SendOnlineTelemetry(int a, int b, ECBase::ECString* s, int d);  // 0x0047D4D0
    void SaveProfileOfferList(Gff4::BlockRef* root);                     // 0x0047C180
    void SaveProfileAddinList(Gff4::BlockRef* root);                     // 0x0047BF60
    void LoadProfileOfferList();                                         // 0x0047F3B0

    char pad_0000[0x6D1C];
    OfferManager* offerMgr;           // +0x6D1C
    ContentManager* contentManager;   // +0x6D20
    ContentManager* contentManager2;  // +0x6D24
    char pad_6D28[0x6F10 - 0x6D28];
    Gff4::RootedFile* file6F10;       // +0x6F10
};
