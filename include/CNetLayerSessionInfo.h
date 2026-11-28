#pragma once

#include "ECBase/ECString.h"

class CNetLayerSessionListEntry;

class CNetLayerSessionInfo
{
  public:
    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();
    CNetLayerSessionInfo *AssignFromListEntry(const CNetLayerSessionListEntry *entry);

  private:
    int unk0;
    unsigned char unk4;
    unsigned char unk5;
    char unk6;
    char unk7;
    ECBase::ECString first;
    int unk24;
    int unk28;
    int unk2C;
    unsigned char unk30;
    char unk31;
    char pad0[0x34 - 0x32];
    ECBase::ECString second;
    ECBase::ECString third;
    short unk6C;
    int unk70;
    int unk74;
};
