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
    unsigned char showInputBox; // +0x138, copied to GUIPopupLayer.InputBox
    LocString tail13c;
};
