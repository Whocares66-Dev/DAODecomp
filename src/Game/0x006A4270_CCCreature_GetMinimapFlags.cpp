// Candidate for 0x006A4270 CCCreature::GetMinimapFlags.

namespace SmartData {
template<class T>
class Attribute {
public:
    __declspec(noinline) T Get();
    int unk[4];
};
template<class T>
__declspec(noinline) T Attribute<T>::Get()
{
    return *(T*)((char*)this + 0xC);
}
}

class CClientExoApp {
public:
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    virtual ~CCObject();
    SmartData::Attribute<int> objectId;  // 0x004
    int pad_014[(0x440 - 0x14) / 4];
};

class CCCreature : public CCObject {
public:
    int pad_440[(0x4E8 - 0x440) / 4];
    SmartData::Attribute<bool> isHostile;  // 0x4E8
    SmartData::Attribute<bool> isInParty;  // 0x4F8
    int pad_508[(0xCB4 - 0x508) / 4];
    SmartData::Attribute<bool> showAsAllyOnMap;  // 0xCB4

    int GetMinimapFlags();
};

// FUNCTION: 0x006A4270
int CCCreature::GetMinimapFlags()
{
    int flags = 0;
    int controlled;
    if (g_clientExoApp == 0)
        controlled = -1;
    else
        controlled = g_clientExoApp->GetControlledCreatureId();

    flags += (controlled == objectId.Get()) ? 8 : 0;
    flags += showAsAllyOnMap.Get() ? 4 : 0;
    flags += isInParty.Get() ? 2 : 0;
    flags += isHostile.Get() ? 1 : 0;
    return flags;
}

