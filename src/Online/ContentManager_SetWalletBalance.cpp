// The original translation unit of the object 0x004A9550..0x004A98E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ContentManager.h"
#include "EclipseGame.h"
#include "GUI/GUIContentManager.h"
#include "LocString.h"
#include "OnlineFeatures.h"
#include "SmartData/Attribute.h"

bool __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url); // 0x004796B0

namespace SmartData
{
typedef Attribute<ECBase::ECString> ECStringAttribute;
template <>
bool operator== <ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>(const ECStringAttribute &a,
                                                                                          const ECStringAttribute &b);
} // namespace SmartData

// FUNCTION: 0x004A9550
void ContentManager::SetWalletBalance(int value)
{
    field_0x18C.Set(value);
}

// FUNCTION: 0x004A9570
bool GUI::GUIContentManager::OpenRedeemCodePage()
{
    ECBase::ECString url(*LocString(0x5b996).GetText());
    ECBase::ECString token(L"");
    if (EclipseGame::Get())
    {
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    }
    if (token.size() != 0)
    {
        url.append(ECBase::ECString(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), url);
    return true;
}

// FUNCTION: 0x004A98A0
template <>
bool SmartData::operator==
    <ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(
        const ECStringAttribute &a, const ECStringAttribute &b)
{
    return const_cast<ECStringAttribute &>(a).GetValueAddress()->operator==(
        *const_cast<ECStringAttribute &>(b).GetValueAddress());
}
