namespace std { template<class T> struct allocator { allocator() {} };
template<class T> class list {
public:
    int pad[4];

    void _Tidy() throw();


};
}
void __cdecl operator_delete(void*) throw();
namespace ECBase {
template<class K> struct ECHashParams { ECHashParams() {} };
template<class K, class V, class P> class ECHashMap {
public:
    int unk0;
    std::list<int> lst;
    void* buf;
    int unk18, unk1c, unk20, unk24, unk28, unk2c;
    __declspec(noinline) void FUN_0040ADE0(const P&, const std::allocator<V>&);
    __forceinline ECHashMap()
    {
        FUN_0040ADE0(P(), std::allocator<V>());
        unk28 = 0;
        unk2c = 0;
    }
    __forceinline ~ECHashMap() throw()
    {
        if (buf)
            operator_delete(buf);
        buf = 0;
        unk18 = 0;
        unk1c = 0;
        lst._Tidy();
    }
};
// Stand-in body: the original helper never reads either empty argument.
// Making that visible lets VC8 share their temporary stack slot.
template<class K, class V, class P>
void ECHashMap<K, V, P>::FUN_0040ADE0(const P&, const std::allocator<V>&)
{
    unk0 = 0;
}
}
namespace Messages {
class Observable { public: virtual ~Observable(); virtual void AddObserver(); int observers; };
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: MessageObserver(); ~MessageObserver(); virtual void OnNotify(void*); };
}
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;

template<class A, class B, class C, class D> class Attribute : public IAttribute, public Messages::Observable {
public:

    virtual void FindMember();
    Attribute(void*);
    virtual ~Attribute();

};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(void*);
    virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject();
};
}
// FUNCTION: 0x005C5D60
SmartData::SmartObject::SmartObject(void* unused)
    : Attribute(&ECBase::ECHashMap<unsigned int, IAttribute*,
                ECBase::ECHashParams<unsigned int> >())
{
}

