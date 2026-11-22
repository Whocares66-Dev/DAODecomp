// Observer.h carries an older Observable and vector family; keep that
// unused family isolated from MessageObserver's canonical base declarations.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
#define wstring vc8_wstring
// These two inherited slots have out-of-line base implementations in this
// hierarchy. Convert only their pure specifiers to static constant initializers;
// the included class still owns the declarations and its layout is unchanged.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
#undef wstring
// Observable.h supplies the concrete observable, with independent support types.
#define Observer ObservableObserver
#define std ObservableHeaderStd
#include "Messages/Observable.h"
#undef std
#undef Observer

// The imported STL's string family is unused by the adopted interfaces.
// Retain the original ABI declaration for the game's out-of-line string calls.
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    int unk0;
    union {
        wchar_t* ptr;
        struct { int a, b, c, d; } buf;
    } storage;
    unsigned size;
    unsigned capacity;
};
}
namespace ECBase {
class ECString;
template<class T> class ECHashParams {};
template<class K,class V,class P> class ECHashMap {};
}
unsigned int __cdecl Crc32Wide(void*, int);
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T> struct AttrSize { enum { n=3 }; }; template<> struct AttrSize<ECBase::ECString> { enum { n=9 }; };
template<class T,class L,class S,class N> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    Attribute(const T&) throw();
    virtual ~Attribute();
    int pad[AttrSize<T>::n];
   
};
template<class L,class S,class N> class Attribute<ECBase::ECString,L,S,N> : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    Attribute(const std::wstring&);
    virtual ~Attribute();
    int pad[AttrSize<ECBase::ECString>::n];
   
};
template<class T,class S,class N> class Attribute<T,NamedMemberLookup,S,N> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
    int pad[12];
   
};
typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> NamedAttribute;
class SmartObject : public Messages::MessageObserver, public NamedAttribute {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
   
};
}
namespace GUI { class DragData : public SmartData::SmartObject {
public:
    DragData();
    virtual ~DragData();
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a058;
SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a080;
SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a090;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0A0;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0C8;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0F0;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a118;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a140;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a168;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a190;
SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1B8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1C8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1D8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1E8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1F8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a208;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a218;
}; }
__forceinline void RegisterDragMember(SmartData::IAttribute* object, unsigned id, void* value, std::wstring* name)
{
    object->AddMember(id, value);
    object->SetMemberName(name, id);
}
// FUNCTION: 0x0060DD80
GUI::DragData::DragData()
 : a058(std::wstring()),
   a080(0U),
   a090(0U),
   a0A0(std::wstring()),
   a0C8(std::wstring()),
   a0F0(std::wstring()),
   a118(std::wstring()),
   a140(std::wstring()),
   a168(std::wstring()),
   a190(std::wstring()),
   a1B8(0),
   a1C8(false),
   a1D8(false),
   a1E8(false),
   a1F8(false),
   a208(false),
   a218(false)
{
    {
        std::wstring name(L"DragImage");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a058, &name);
    }
    {
        std::wstring name(L"AbilityID");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a080, &name);
    }
    {
        std::wstring name(L"ObjectID");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a090, &name);
    }
    {
        std::wstring name(L"ItemTag");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a0A0, &name);
    }
    {
        std::wstring name(L"RefTemplate");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a0C8, &name);
    }
    {
        std::wstring name(L"DragSource");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a0F0, &name);
    }
    {
        std::wstring name(L"OnPickupCallback");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a118, &name);
    }
    {
        std::wstring name(L"OnValidDropCallback");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a140, &name);
    }
    {
        std::wstring name(L"OnInvalidDropCallback");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a168, &name);
    }
    {
        std::wstring name(L"DragAbortAttribute");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a190, &name);
    }
    {
        std::wstring name(L"StackSize");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a1B8, &name);
    }
    {
        std::wstring name(L"InfiniteStock");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a1C8, &name);
    }
    {
        std::wstring name(L"OwnedByStore");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a1D8, &name);
    }
    {
        std::wstring name(L"OwnedByBook");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a1E8, &name);
    }
    {
        std::wstring name(L"OwnedByInventory");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a1F8, &name);
    }
    {
        std::wstring name(L"OwnedByQuickbar");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a208, &name);
    }
    {
        std::wstring name(L"Indestructible");
        wchar_t* text = name.storage.ptr;
        if (name.capacity < 8)
            text = (wchar_t*)&name.storage.buf;
        unsigned id = Crc32Wide(text, name.size);
        RegisterDragMember(this, id, &a218, &name);
    }
}
