#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"

namespace GUI
{
// DragonAgeGUISystem allocates 0xE8 bytes at 0x00615678.
class GUICustomLoading : public GUIScene
{
  public:
    virtual ~GUICustomLoading(); // override slot 4, 0x00728D90
    virtual void Close();        // override slot 6, 0x007281D0
    GUICustomLoading(); // 0x00728BC0

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        loadingImage; // +0xC0
};
} // namespace GUI
