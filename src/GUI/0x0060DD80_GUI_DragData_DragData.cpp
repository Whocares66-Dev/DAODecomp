#include "Messages/MessageReceiver.h"
// Local correction: Observable is supplied by its IObservable hierarchy.
namespace Messages { class Observable; class Observer; }
namespace Core {
template<class T> struct VectorOps {
    void VectorRemoveValue(T& value);
    int VectorIndexOf(T* value);
    void push_back(T* value);
};
}
namespace std {
template<class T> struct vector : public Core::VectorOps<void*> {
    explicit vector(unsigned int count);
    void _Tidy() throw();
    static T s_default;
    __forceinline ~vector() throw() { ((vector<void*>*)this)->_Tidy(); }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count) : std::vector<T>(count) {}
    int unk0;
    T* begin;
    T* end;
    int cap;
    void Clear(bool keep);
    __forceinline unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(((int)end - (int)begin) >> 2); }
    __forceinline T& operator[](unsigned int i) {
        if (begin == 0 || i >= size()) return std::vector<T>::s_default;
        T* volatile* p = (T* volatile*)&begin;
        return (*p)[i];
    }
};
}
namespace Messages {
class Observer {
public:
    Observer();
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void StopObserving(void* observable);
    void ObservableDestroyed(void* observable);
    void Observe(void* observable);
    void StopObservingAll();
private:
    ECBase::ECDynArray<Observable*> observed;
};
}


#include "Messages/IObservable.h"
// Local header correction: IAttribute's HasMember and GetMemberId have implementations.


class Stub {
public:
    void* GetAddress_0xC();
    class TailCallVirtual {
    public:
        void TailCallVirtual_0xC(void* owner);
    };
};
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();


};
}



namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
    void* observers;
};
}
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
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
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
