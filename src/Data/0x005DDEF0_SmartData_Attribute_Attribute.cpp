#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Observable keeps a compact vector declaration separate from the VC8 STL.
#define vector ObserverVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
class TlkString { public: int pad[2]; std::wstring text; };
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
inline IAttribute::~IAttribute() {}
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public T, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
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
    virtual void vf48();
};
}
// FUNCTION: 0x005DDEF0
template<> SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute() {}


