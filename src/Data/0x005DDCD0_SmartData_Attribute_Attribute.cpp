#define _HASH_MAP_ // IAttribute does not use hash_map; retain Observable's vector declarations.
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();

struct TlkString { unsigned char a00; int a04; std::wstring s08; unsigned char b24, b25, b26; };
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
class Storage { public: Storage(const TlkString* v, Core::Vector*& observers) : value(*v) { observers = 0; } TlkString value; };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Storage, public ObserverNotification { public: Attribute(const T* value); virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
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
    virtual void vf48(); };
}
// FUNCTION: 0x005DDCD0
template<> SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const TlkString* value) : Storage(value, observers) {}




