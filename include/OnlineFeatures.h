#pragma once
class OfferManager;

class OnlineFeatures {
public:
    char pad_0000[0x6D1C];
    OfferManager* offerMgr;  // +0x6D1C
};
