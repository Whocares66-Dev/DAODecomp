#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad0;
    wchar_t* ptr;
    int pad1[3];
    int length;
    unsigned int capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class K, class V, class P> class ECHashMap;
template<class K> struct ECHashParams;
}

class LocString;
class TlkString;
namespace ECBase { class ECString; }
namespace SmartData {
class NamedMemberLookup; class NoMemberLookup; class InternalStorage; class ObserverNotification;
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
    virtual void* HasMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void*, unsigned int);
};
template<class T, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void* FindMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void*, unsigned int);
};
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const LocString&);
    ~Attribute();
    int pad[13];
};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::wstring&);
    ~Attribute();
    int pad[10];
};
}

class CGameObject {
public:
    virtual ~CGameObject();
    int pad[5];
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void*);
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
}

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    int pad[13];
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    int pad[0x13c / 4 - 1];
};

class LocString {
public:
    LocString();
    void Reset();
    unsigned char resolved;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class CCObject : public CGameObject, public SmartData::SmartObject, public EffectsHolder, public SEffectsHolder {
public:
    CCObject(int a, unsigned int b);
    unsigned char visible;
    char pad0[0x440 - 0x1ad];
};

typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> MapNoteAttr;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IconAttr;

class CCWayPoint : public CCObject {
public:
    CCWayPoint(unsigned int objectId);
    virtual ~CCWayPoint();
    int hasMapNote;
    int mapNoteEnabled;
    int mapNoteType;
    MapNoteAttr mapNote;
    IconAttr icon;
};

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
__forceinline void Register(Attr* attr, void* member, const wchar_t* name) {
    std::wstring a(name);
    wchar_t* data = a.ptr;
    if (a.capacity < 8) data = (wchar_t*)&a.ptr;
    unsigned int h = Crc32Wide(data, a.length);
    attr->AddMember(h, member);
    attr->SetMemberName(&a, h);
}
// FUNCTION: 0x007C3A30
CCWayPoint::CCWayPoint(unsigned int objectId)
    : CCObject(0xd, objectId), mapNote(LocString()), icon(std::wstring())
{
    visible = 0;
    hasMapNote = 0;
    mapNoteEnabled = 0;
    mapNoteType = 0;
    Register(this, &mapNote, L"MapNote");
    Register(this, &icon, L"Icon");
}
