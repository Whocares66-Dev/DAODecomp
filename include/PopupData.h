#pragma once
#include <LocString.h>

class PopupData
{
  public:
    PopupData();
    ~PopupData();
    LocString first;
    LocString locs28[4];
    ECBase::ECString slots[4];
    int pad138;
    LocString tail13c;
};
