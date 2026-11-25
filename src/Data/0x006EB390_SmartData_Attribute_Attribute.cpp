#define _HASH_MAP_
#include <string>
#include <new>
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
struct TlkString { unsigned char unk00; int unk04; std::wstring unk08; unsigned char unk24, unk25, unk26; };
namespace SmartData {
class NoMemberLookup {};
class ObserverNotification : public Messages::Observable { public: ObserverNotification() : Messages::Observable(Initialize(this)) {} static Messages::Observable& Initialize(Messages::Observable* p) { p->observers = 0; return *p; } virtual ~ObserverNotification(); };
template<class T, class L, class S, class N> class Attribute;
class InternalStorage { public: InternalStorage(const Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>&); };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public S, public N {
public: Attribute(const Attribute&); virtual void* FindMember(unsigned int token);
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
 virtual void vf48(); virtual ~Attribute(); int unk0C[10];
};
__forceinline InternalStorage::InternalStorage(const Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>& src) {
 const TlkString& value = *(const TlkString*)((const char*)&src + 12);
 TlkString* dest = (TlkString*)this;
 dest->unk00 = value.unk00;
 dest->unk04 = value.unk04;
 dest->unk08.std::basic_string<wchar_t>::basic_string<wchar_t>(value.unk08);
 dest->unk24 = value.unk24;
 dest->unk25 = value.unk25;
 dest->unk26 = value.unk26;
}
}
// FUNCTION: 0x006EB390
template<> SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& src) : InternalStorage(src) {}


