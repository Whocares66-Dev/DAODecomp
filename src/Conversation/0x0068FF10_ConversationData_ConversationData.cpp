namespace ECBase { template<class T> class ECDynArray; }
// Constructs conversation attributes, registers their names, and binds the object token.
#include <windows.h>
#include "ECBase/ECString.h"
// The named lookup table inherits concrete IAttribute implementations for
// these two slots. Keep their original signatures and vtable positions.
#undef RegisterClass
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageReceiver.h"

#include "Messages/Observer.h"

#include "Messages/Observable.h"

#include "Messages/MessageObserver.h"

namespace std {
template<> vector<void*>::vector(size_type count);
template<> void vector<void*>::_Tidy() throw();
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
class Response;
namespace SmartData {
class NoMemberLookup {}; class IndexedPointerMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class O> class Attribute;
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const ECBase::ECString& value);
    ~Attribute();
    int pad[10];
};
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const bool& value) throw();
    ~Attribute() throw();
    int pad[4];
};
template<> class Attribute<ECBase::ECDynArray<Response*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::vector<void*>& value);
    ~Attribute() throw();
    int pad[7];
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    int pad[12];
};
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    SmartObject();
    virtual void* GetOwner();
};
typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> StringAttribute;
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> BoolAttribute;
typedef Attribute<ECBase::ECDynArray<Response*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> ResponsesAttribute;
class TokenObject {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, SmartObject* object);
    int pad0;
    TokenObject inner4;
};
}



class GameModeDialog;

class ConversationData : public SmartData::SmartObject {
public:
    ConversationData(GameModeDialog* ownerDialog);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ConversationData();
    SmartData::StringAttribute npcLine;
    SmartData::StringAttribute picture;
    SmartData::ResponsesAttribute responses;
    SmartData::BoolAttribute responsesReady;
    SmartData::BoolAttribute hasVO;
    GameModeDialog* owner;
};

static __forceinline void RegisterMember(SmartData::IAttribute& table, void* member, const ECBase::ECString& name)
{
    unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
    table.AddMember(key, member);
    table.SetMemberName(const_cast<ECBase::ECString*>(&name), key);
}

static __forceinline void RegisterToken(SmartData::SmartObject* object, const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
    tm->SetObject(key, object);
    tm->inner4.SetMemberName(const_cast<ECBase::ECString*>(&name), key);
}

// FUNCTION: 0x0068FF10
ConversationData::ConversationData(GameModeDialog* ownerDialog)
    : SmartObject(),
      npcLine(ECBase::ECString()),
      picture(ECBase::ECString()),
      responses(std::vector<void*>(0)),
      responsesReady(false),
      hasVO(false)
{
    owner = ownerDialog;
    RegisterMember(*this, &npcLine, L"NPCLine");
    RegisterMember(*this, &responses, L"Responses");
    RegisterMember(*this, &responsesReady, L"ResponsesReady");
    RegisterMember(*this, &picture, L"Picture");
    RegisterMember(*this, &hasVO, L"HasVO");
    RegisterToken(this, L"Conversation");
}
