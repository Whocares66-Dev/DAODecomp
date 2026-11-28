namespace std
{
template <class T> class _Tree_iterator
{
  public:
    int pad[2];
};
template <class A, class B> class pair
{
  public:
    __declspec(noalias) pair();
    A first;
    B second;
};
template <class T> class vector
{
  public:
    __declspec(noalias) void push_back(void *value);
    int pad[4];
};
} // namespace std

namespace SmartData
{
template <class T> class Attribute;
template <> class Attribute<unsigned int>
{
  public:
    unsigned int Get();
    int pad[3];
};
template <> class Attribute<bool>
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(bool v);
};
} // namespace SmartData

template <class T> class DefaultSet
{
  public:
    __declspec(noalias) unsigned int *Begin(void *out);
    __declspec(noalias) unsigned int *Next(void *out);
    int pad[4];
};

class CCParty
{
  public:
    char pad0[0x1e4];
    unsigned int joinGroupId;
};

class CCCreature;
class GroupHostility
{
  public:
    int IsCreatureHostileToGroup(unsigned int group, CCCreature *creature);
};

class CCCreature
{
  public:
    char pad0[4];
    SmartData::Attribute<unsigned int> unk4;
    char pad1[0x3c0 - 4 - sizeof(SmartData::Attribute<unsigned int>)];
    unsigned int groupId;
    char pad2[0x4e8 - 0x3c4];
    SmartData::Attribute<bool> isHostile;
    char pad3[0xc18 - 0x4e8 - sizeof(SmartData::Attribute<bool>)];
    DefaultSet<int> perceivedIds;
    std::vector<unsigned int> pendingHostilityChanged;

    CCParty *GetParty();
    void QueuePerceivedOfGroup(unsigned int group);
};

class CClientExoApp
{
  public:
    char pad0[0x1b0];
    GroupHostility *groupHostility;
    CCCreature *GetCreatureById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x006B8470
void CCCreature::QueuePerceivedOfGroup(unsigned int group)
{
    std::pair<std::_Tree_iterator<int>, bool> it;
    unsigned int *p = perceivedIds.Begin(&it);
    unsigned int id = *p;
    unsigned int wanted = group;
    while (it.second)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(id);
        if (c != 0 && c->groupId == wanted)
        {
            group = c->unk4.Get();
            pendingHostilityChanged.push_back(&group);
        }
        p = perceivedIds.Next(&it);
        id = *p;
    }
    CCParty *party = GetParty();
    if (party->joinGroupId != wanted)
        return;
    bool result = g_clientExoApp->groupHostility->IsCreatureHostileToGroup(wanted, this) == 1;
    isHostile.SetValue(result);
}
