// Candidate for 0x006B3240 CCCreature::AddPerceived.

namespace SmartData
{
class Attribute
{
  public:
    int pad0[1];
    unsigned int Get();
};
} // namespace SmartData

namespace std
{
template <class K> struct set
{
    int pad0[4];
    void insert(const K *key);
};
} // namespace std

class CClientExoApp;
class CCParty;
extern CClientExoApp *g_clientExoApp;

class CClientExoApp
{
  public:
    CCParty *GetParty();
};

class CCCreature
{
  public:
    int pad0[1];
    SmartData::Attribute attr4; // 0x004
    char pad1[0xB80 - 0x08];
    unsigned char seenByParty; // 0xB80
    char pad2[0xC18 - 0xB81];
    std::set<unsigned int> perceivedIds; // 0xC18

    void SendPerceptionAppear(CCCreature *who, int a, int b);
    bool IsActivePartyMember();
    void AddPerceived(CCCreature *other, bool flag);
};

// FUNCTION: 0x006B3240
void CCCreature::AddPerceived(CCCreature *other, bool flag)
{
    if (!flag)
    {
        unsigned int id = other->attr4.Get();
        perceivedIds.insert(&id);
    }
    SendPerceptionAppear(other, 0, 0);
    g_clientExoApp->GetParty();
    if (IsActivePartyMember() && other != 0)
    {
        other->seenByParty = 1;
    }
}
