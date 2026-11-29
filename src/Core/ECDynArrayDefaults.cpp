#include <d3d9.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include "Math/CollisionOutputParameter.h"
#include "SmartData/Attribute.h"
#include "SmartData/TokenPath.h"

class CCCreature;
class CCItem;
class CGameEffect;
class CScriptEvent;
class HostilityRow;
class SavedBark;
namespace Messages
{
class Message;
}
namespace ECBase
{
struct unk_ptr
{
    void *p;
};
} // namespace ECBase

namespace ECBase
{
template <> D3DMULTISAMPLE_TYPE ECDynArray<D3DMULTISAMPLE_TYPE>::s_default = D3DMULTISAMPLE_NONE;
template <> SmartData::TokenPath ECDynArray<SmartData::TokenPath>::s_default;
template <> char *ECDynArray<char *>::s_default = 0;
template <> CCCreature *ECDynArray<CCCreature *>::s_default = 0;
template <> CCItem *ECDynArray<CCItem *>::s_default = 0;
template <> CGameEffect *ECDynArray<CGameEffect *>::s_default = 0;
template <> CScriptEvent *ECDynArray<CScriptEvent *>::s_default = 0;
template <> HostilityRow *ECDynArray<HostilityRow *>::s_default = 0;
template <> Messages::Message *ECDynArray<Messages::Message *>::s_default = 0;
template <> SavedBark *ECDynArray<SavedBark *>::s_default = 0;
template <> unsigned short ECDynArray<unsigned short>::s_default = 0;
template <> unk_ptr ECDynArray<unk_ptr>::s_default = {0};
template <> Math::CollisionOutputParameter ECDynArray<Math::CollisionOutputParameter>::s_default;
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
    ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                    SmartData::ObserverNotification> >::s_default;
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>
    ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                    SmartData::ObserverNotification> >::s_default;
template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
    ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                    SmartData::ObserverNotification> >::s_default;
} // namespace ECBase
