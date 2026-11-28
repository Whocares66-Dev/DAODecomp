#include "SmartData/Attribute.h"
#include "CResRef.h"
#include <map>
#include <string>
#include <set>
#include "SmartData/SmartObject.h"
namespace std
{
template <> basic_string<wchar_t>::~basic_string();
template <> basic_string<wchar_t>::basic_string();
template <> basic_string<wchar_t> &basic_string<wchar_t>::operator=(const basic_string<wchar_t> &);
template <> void set<int>::_Mybase::const_iterator::_Dec();
template <> set<int>::iterator set<int>::_Mybase::insert(set<int>::iterator, const int &);
} // namespace std
#include "Quaternion.h"
#include "ResRef.h"
#include <new>
#include <vector>
#include "SEffectsHolder.h"
#include "CGameObject.h"
#include "LocString.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <> class vector<unsigned int>
{
    typedef unsigned int T;

  public:
    int pad;
    T *first;
    T *last;
    T *end;
    struct iterator
    {
        vector *owner;
        T *ptr;
        iterator(T *p, vector *v) : owner(v), ptr(p)
        {
            if (!(v != 0 && v->first <= p && p <= v->last))
                _invalid_parameter_noinfo();
        }
    };
    iterator insert(iterator, const T &);
    unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    unsigned capacity() const
    {
        return first == 0 ? 0 : end - first;
    }
    static __forceinline T *Fill(T *dest, const T &v)
    {
        *dest = v;
        return dest + 1;
    }
    void push_back(const T &v)
    {
        if (size() < capacity())
            last = Fill(last, v);
        else
            insert(iterator(last, this), v);
    }
};
} // namespace std
extern "C" void __cdecl _invalid_parameter_noinfo();

#include "TlkString.h"
namespace SmartData
{

template <> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    TlkString *GetAddress_0xC();
    int pad;
};
} // namespace SmartData

class CResGFF
{
  public:
    float ReadFieldFLOAT(unsigned *, const char *, int *, float);
    int ReadFieldINT(unsigned *, const char *, int *, int);
    unsigned char ReadFieldBYTE(unsigned *, const char *, int *, unsigned char);
    unsigned ReadFieldDWORD(unsigned *, const char *, int *, unsigned);
    LocString ReadFieldCExoLocString(unsigned *, const char *, int *, void *);
    ECBase::ECString ReadFieldCExoString(unsigned *, const char *, int *, const ECBase::ECString &);
    ResRef ReadFieldCResRef(unsigned *, const char *, int *, const CResRef &);
    int GetStruct(unsigned *, unsigned *, const char *);
    int GetList(void *, unsigned *, const char *);
    int GetListCount(void *);
    int GetListElement(unsigned *, void *, unsigned);
};
class EventListener
{
  public:
    int pad[5];
    EventListener();
    int ReadFromGff3(void *, unsigned *);
};
__forceinline void PushEventListener(std::vector<unsigned int> &listeners, const unsigned int &value,
                                     EventListener *listener)
{
    if (listeners.size() < listeners.capacity())
        listeners.last = std::vector<unsigned int>::Fill(listeners.last, (unsigned int)listener);
    else
        listeners.insert(std::vector<unsigned int>::iterator(listeners.last, &listeners), value);
}
__forceinline void ReadAndPushEventListener(std::vector<unsigned int> &listeners, EventListener *listener,
                                            const unsigned int &value, CResGFF *gff, unsigned *item)
{
    listener->ReadFromGff3(gff, item);
    PushEventListener(listeners, value, listener);
}
class ScriptVariableTable
{
  public:
    void ReadFromGff3(void *, void *, int, bool);
};
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder
{
  public:
    virtual void vf074();
    virtual void vf078();
    virtual void vf07C();
    virtual void vf080();
    virtual void vf084();
    virtual void vf088();
    virtual void vf08C();
    virtual void vf090();
    virtual void vf094();
    virtual void vf098();
    virtual void vf09C();
    virtual void vf0A0();
    virtual void vf0A4();
    virtual void vf0A8();
    virtual void vf0AC();
    virtual void vf0B0();
    virtual void vf0B4();
    virtual void vf0B8();
    virtual void vf0BC();
    virtual void vf0C0();
    virtual void vf0C4();
    virtual void vf0C8();
    virtual void vf0CC();
    virtual void vf0D0();
    virtual void vf0D4();
    virtual void vf0D8();
    virtual void vf0DC();
    virtual void vf0E0();
    virtual void vf0E4();
    virtual void vf0E8();
    virtual void vf0EC();
    virtual void vf0F0();
    virtual void vf0F4();
    virtual void vf0F8();
    virtual void vf0FC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void ForScript_SetLocName(const LocString &);
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void SetAILevel(int);
    char pad078[0xb8 - 0x78];
    ECBase::ECString tagText;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        nameAttribute;
    char pad0d8[0x120 - 0xd8];
    Math::Vector4f position;
    char pad130[0x10];
    Quaternion placementRotation;
    char pad150[0x1cc - 0x150];
    ECBase::ECString templateName;
    char pad1e8[0x26c - 0x1e8];
    ECBase::ECString eventScriptName;
    unsigned char eventScriptSet;
    char pad289[3];
    std::set<int> disabledEvents;
    std::vector<unsigned int> eventListeners;
    char pad2a8[8];
    int aiLevel, aiLevelLock;
    char pad2b8[4];
    bool destroyable;
    char pad2bd[3];
    unsigned immortal;
    bool plot, active;
    char pad2c6[0x1a];
    ScriptVariableTable scriptVariables;
    char pad2e1[0x3b4 - 0x2e1];
    unsigned lastHostileActor, reactionOverrideSet, reactionOverrideValue, groupId;
    int teamId, field3c8;
    float interactionRadius;
    char pad3d0[8];
    CResRef resRef;
    void SetPosition(const Math::Vector4f *, bool);
    void SetOrientation(const __m128 *);
    int ReadFields(CResGFF *, unsigned *, unsigned);
};
// FUNCTION: 0x0069AAD0
int CCObject::ReadFields(CResGFF *gff, unsigned *handle, unsigned flags)
{
    int success;
    int result;
    __declspec(align(16)) Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    float x = position.x;
    pos.x = gff->ReadFieldFLOAT(handle, "XPosition", &success, x);
    result = success & 1;
    float y = position.y;
    pos.y = gff->ReadFieldFLOAT(handle, "YPosition", &success, y);
    result &= success;
    float z = position.z;
    pos.z = gff->ReadFieldFLOAT(handle, "ZPosition", &success, z);
    result &= success;
    SetPosition(&pos, false);
    placementRotation.x = gff->ReadFieldFLOAT(handle, "XOrientation", &success, 0.0f);
    result &= success;
    placementRotation.y = gff->ReadFieldFLOAT(handle, "YOrientation", &success, 0.0f);
    result &= success;
    placementRotation.z = gff->ReadFieldFLOAT(handle, "ZOrientation", &success, 0.0f);
    result &= success;
    placementRotation.w = gff->ReadFieldFLOAT(handle, "WOrientation", &success, 1.0f);
    result &= success;
    {
        __declspec(align(16)) Math::Vector4f axis;
        SetOrientation((__m128 *)placementRotation.GetYAxis((Vector3 *)&axis));
    }
    ForScript_SetLocName(gff->ReadFieldCExoLocString(handle, "LocName", &success, nameAttribute.GetAddress_0xC()));
    result &= success;
    ECBase::ECString tag = gff->ReadFieldCExoString(handle, "Tag", &success, tagText);
    if (tag.size())
        tagText = tag;
    int a = gff->ReadFieldINT(handle, "Active", &success, 0);
    if (success)
        active = a != 0;
    ResRef temp = gff->ReadFieldCResRef(handle, "TemplateResRef", &success, CResRef(""));
    if (success)
        temp.ToString(&templateName);
    ResRef event = gff->ReadFieldCResRef(handle, "EventScript", &success, CResRef(""));
    if (success && ((CResRef *)&event)->GetLength())
    {
        ECBase::ECString s;
        event.ToString(&s);
        eventScriptName = s;
        eventScriptSet = 0;
    }
    destroyable = gff->ReadFieldBYTE(handle, "IsDestroyable", &success, destroyable) != 0;
    plot = gff->ReadFieldBYTE(handle, "Plot", &success, plot) != 0;
    immortal = gff->ReadFieldBYTE(handle, "Immortal", &success, (unsigned char)immortal);
    unsigned es, item;
    struct
    {
        unsigned handle;
        char label[16];
    } list;
    gff->GetStruct(&es, handle, "EventScripts");
    gff->GetList(&list, &es, "EnabledEvents");
    int i = 0;
    while (i < gff->GetListCount(&list))
    {
        gff->GetListElement(&item, &list, i);
        int id = gff->ReadFieldINT(&item, "EventId", &success, 0);
        std::set<int>::iterator it = disabledEvents.end();
        it._Dec();
        disabledEvents.insert(it, id);
        ++i;
    }
    gff->GetList(&list, &es, "EventListeners");
    for (i = 0; i < gff->GetListCount(&list); ++i)
    {
        gff->GetListElement(&item, &list, i);
        EventListener *listener = new EventListener;
        ReadAndPushEventListener(eventListeners, listener, (unsigned int)listener, gff, &item);
    }
    lastHostileActor = gff->ReadFieldDWORD(handle, "LastHostileActor", &success, lastHostileActor);
    reactionOverrideSet = gff->ReadFieldBYTE(handle, "GroupOverridden", &success, (unsigned char)reactionOverrideSet);
    reactionOverrideValue =
        gff->ReadFieldBYTE(handle, "GroupForceHsti", &success, (unsigned char)reactionOverrideValue);
    groupId = gff->ReadFieldDWORD(handle, "GroupId", &success, groupId);
    teamId = gff->ReadFieldINT(handle, "TeamId", &success, teamId);
    field3c8 = teamId;
    _ReadWriteBarrier();
    int level = aiLevel;
    level = gff->ReadFieldINT(handle, "AILevel", &success, level);
    if (success)
    {
        SetAILevel(level);
        aiLevelLock = 1;
    }
    interactionRadius = gff->ReadFieldFLOAT(handle, "InteractRadius", &success, interactionRadius);
    int effect[3] = {0, 0, 0};
    static_cast<SEffectsHolder *>(this)->ReadFromSave(gff, handle, effect);
    scriptVariables.ReadFromGff3(gff, handle, 1, (flags & 1) != 1);
    resRef.CopyLowered((const CResRef &)gff->ReadFieldCResRef(handle, "Conversation", &success, resRef));
    return result;
}
