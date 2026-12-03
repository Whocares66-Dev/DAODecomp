#pragma once
#define DAO_SMARTDATA_ATTRIBUTE_REAL // CGameObject.h: the legacy Attribute
                                     // steps aside
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/ExplicitObjectIDMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/CustomStorage.h"
#include "SmartData/ObserverNotification.h"
namespace ECBase
{
template <class T> class ECDynArray;
}
class LocString;
class TlkString;
namespace SmartData
{
// Set's parameter (slot 21): a class-type value by const reference, a scalar or
// pointer by value. Every class instantiation's Set reads the value through its
// one pointer argument and returns with ret 4 (TlkString 0x005DDF60, whose
// callers push the address of a 0x28-byte TlkString: CCItem::SetDescription
// 0x00752E20, SETDEATHHINT 0x00660EA2; ECString 0x00403380, ECDynArray<int>
// 0x004ACA00, ECDynArray<Attribute<TlkString> > 0x006F1750); the scalar ones
// read the value from the stack (int 0x004A97D0, short 0x004985C0, bool
// 0x007358C0, float 0x005DDBC0). All return this.
template <class T, bool IsClass = __is_class(T)> struct AttributeArg
{
    typedef T Type;
};
template <class T> struct AttributeArg<T, true>
{
    typedef const T &Type;
};
// Attribute<TlkString>'s callers pass LocString values with no conversion: the
// pushed argument is LocString's constructor's return (0x004D1BD0 in
// GUIDeath::Close 0x0072E27F, 0x004D1C70 in SETDEATHHINT 0x00660E91 and
// CCCreatureStats::SetClassName 0x0071A017) or Command::GetDisplayName's
// LocString (0x006AE58A), and Set compares with LocString::operator!=
// (0x005DDF6F).
template <> struct AttributeArg<TlkString, true>
{
    typedef const LocString &Type;
};
#define DAO_SMARTDATA_ATTRIBUTE_SLOTS                                                                                  \
    virtual void *FindMember(unsigned int);                                                                            \
    virtual ~Attribute();                                                                                              \
    virtual bool HasMember(unsigned int);                                                                              \
    virtual void AddMember(unsigned int, void *);                                                                      \
    virtual void RemoveMember(unsigned int);                                                                           \
    virtual unsigned char SetMemberName(void *, unsigned int);                                                         \
    virtual unsigned int GetMemberId(void *);                                                                          \
    virtual void *GetMemberName(unsigned int);                                                                         \
    virtual bool vf20();                                                                                               \
    virtual void NotifyObservers();                                                                                    \
    virtual void SetFromText(void *);                                                                                  \
    virtual void *GetTextInto(void *);                                                                                 \
    virtual ECBase::ECString GetText();                                                                                \
    virtual double GetNumber();                                                                                        \
    virtual int *GetTypeTag();                                                                                         \
    virtual bool SetFromAttribute(void *);                                                                             \
    virtual int GetMemberCount();                                                                                      \
    virtual void *CreateMemberIterator();                                                                              \
    virtual Messages::Observable *GetObservable();                                                                     \
    virtual void *GetOwner();                                                                                          \
    virtual void RefreshData();                                                                                        \
    virtual Attribute *Set(typename AttributeArg<T>::Type);
template <class T, template <class> class L = NoMemberLookup, template <class> class S = InternalStorage,
          class N = ObserverNotification>
class Attribute : public IAttribute, public L<T>, public S<T>, public N
{
  public:
    // The value defaults to T(): ECDynArray<Attribute<unsigned int>
    // >::ECDynArray(unsigned int) 0x0076B590 fills its count through resize with
    // Attribute<unsigned int>::Attribute 0x004A9730 called on a zero temporary.
    Attribute(const T & = T()) throw();
    Attribute(const Attribute &) throw();
    // out of line, const (operator== below calls it on const attributes):
    // 0x0053CC40 (mov eax, [ecx+0xC]; 4-byte values), <bool> 0x00838210,
    // <short> 0x00424010, <float> 0x00478290
    T Get() const throw();
    T &GetRef()
    {
        return this->value;
    }
    // out of line in the exe: callers copy the value from the address it returns
    // (0x006B156D, folded at 0x00403C70, which returns this+0xC)
    T *GetValueAddress();
    // out of line for <int> (0x00621ED0, thiscall, ret 4): Set(Get() + amount),
    // returns this
    Attribute &operator+=(T amount);
    DAO_SMARTDATA_ATTRIBUTE_SLOTS
    // slot 21: scalars by value; returns this (Attribute<int> 0x004A97D0, <short>
    // 0x004985C0: mov eax, esi; ret 4)
};
// Two attributes compare their values, __cdecl with both by address (<int>
// and pointers 0x0062BA50, <bool> 0x006334D0, <short> 0x0069FC20, <TlkString>
// 0x006F0C40, <float> 0x007B1CA0). Out of line: std::find and the vectors'
// operator== call it on const elements (std::_Mismatch 0x006335C0, std::find
// 0x00765C80).
template <class T, template <class> class L, template <class> class S, class N>
bool operator==(const Attribute<T, L, S, N> &a, const Attribute<T, L, S, N> &b)
{
    return a.Get() == b.Get();
}
// Arrays: the constructors can throw (the array's copy allocates), so callers
// keep the unwinding state around the call; scalar and pointer values (the
// primary template) construct without it.
template <class E, template <class> class L, template <class> class S, class N>
class Attribute<ECBase::ECDynArray<E>, L, S, N>
    : public IAttribute, public L<ECBase::ECDynArray<E> >, public S<ECBase::ECDynArray<E> >, public N
{
  public:
    typedef ECBase::ECDynArray<E> T;
    Attribute(const T &);
    Attribute(const Attribute &);
    T Get();
    T &GetRef()
    {
        return this->value;
    }
    T *GetValueAddress();
    // the address for a change the caller then announces with NotifyObservers;
    // out of line, folded at 0x00403C70 with GetValueAddress: CCItem::RemoveProperty
    // calls it again for the same attribute after a lookup (0x007562FF, 0x0075634D)
    T *GetValueAddressForChange();
    // slot 21 (in the slot list) takes the array by address and returns this
    // (0x005E3940, 0x005E4020: the argument goes to the array's out-of-line
    // operator!= and operator=; SetFromText 0x005E4060 passes the address of its
    // local copy)
    DAO_SMARTDATA_ATTRIBUTE_SLOTS
    // slot 21: the array by address, returns this (<ECDynArray<ECString>>
    // 0x004AC7B0, <ECDynArray<int>> 0x004ACA00: the argument pointer goes to the
    // array's operator!=, ret 4, mov eax, esi)
};
// Out of line, one per array type (0x005DAE50, 0x005E3C10, 0x005E4B20;
// 0x004ACAC0 for ECDynArray<ECString>): the array emptied by assigning a new
// one (`*array = A(0)`), the text unused. The array attributes' SetFromText
// call it on a copy of the value.
template <class A> void ArrayFromText(void *text, A *array);
template <template <class> class L, template <class> class S, class N>
class Attribute<ECBase::ECString, L, S, N>
    : public IAttribute, public L<ECBase::ECString>, public S<ECBase::ECString>, public N
{
  public:
    // The value defaults to an empty string: the vector's resize(count)
    // 0x005E1070 builds its pad element with this constructor (0x00403280) on
    // ECString() (0x004C0D90).
    Attribute(const ECBase::ECString &value = ECBase::ECString());
    // 0x0048D190: copies the other attribute's string (its +0xC) into +0xC
    Attribute(const Attribute &);
    ECBase::ECString &GetRef()
    {
        return this->value;
    }
    // The default string attribute compares both operands by address on the stack.
    bool __cdecl operator==(const Attribute &other); // 0x004A98A0
    ECBase::ECString *GetValueAddress();
    // out of line in the exe, the shared 0x0053CC40 (mov eax, [ecx+0xC]): the
    // string an ExternalStorage attribute points at (Attribute<ECString,
    // NoMemberLookup, ExternalStorage> 0x00696760 SetFromText, 0x00696800
    // GetTextInto)
    ECBase::ECString *Get() const;
    virtual void *FindMember(unsigned int);
    virtual ~Attribute();
    virtual bool HasMember(unsigned int);
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual unsigned int GetMemberId(void *);
    virtual void *GetMemberName(unsigned int);
    virtual bool vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual ECBase::ECString GetText();
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
    virtual int GetMemberCount();
    virtual void *CreateMemberIterator();
    virtual Messages::Observable *GetObservable();
    virtual void *GetOwner();
    virtual void RefreshData();
    virtual Attribute *Set(const ECBase::ECString &);
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                InternalStorage, ObserverNotification>
    : public IAttribute,
      public NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >,
      public InternalStorage<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >,
      public ObserverNotification
{
  public:
    // 0x005C5C20 (the TokenManager constructor 0x005C7470 and SmartObject's
    // 0x005C5CA0 pass a temporary table)
    Attribute(const ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > &value);
    // The table's slots 2, 6, 9, 14 and 15, written as VC8 explicit overrides of IAttribute's slots in the class body
    // (0x00407230, 0x00406000, 0x006EB1D0, 0x005C6280, 0x006CD820).
    // The table has an entry at or after the key: 0 or 1.
    static __forceinline int HasKey(
        ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *h, unsigned int key)
    {
        if (!h->empty())
        {
            ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >::iterator endIt =
                h->end();
            ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >::iterator it =
                h->lower_bound(key);
            if (it != endIt)
            {
                return 1;
            }
        }
        return 0;
    }
    virtual bool IAttribute::HasMember(unsigned int id)
    {
        const int found = HasKey(GetValueAddress(), id);
        bool result;
        // HasKey produces 0 or 1. The low byte is the VC8 bool result.
        *(char *)&result = (char)found;
        return result;
    }
    virtual unsigned int IAttribute::GetMemberId(void *name)
    {
        const ECBase::ECString &s = *(const ECBase::ECString *)name;
        return Crc32Wide((void *)s.c_str(), s.size());
    }
    virtual void IAttribute::NotifyObservers()
    {
        Messages::Observable *observable = reinterpret_cast<Messages::Observable *>(reinterpret_cast<char *>(this) + 4);
        void (Messages::Observable::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (observable->*notify)(this);
    }
    virtual int *IAttribute::GetTypeTag()
    {
        extern const int DAT_00AFFD3C;
        return const_cast<int *>(&DAT_00AFFD3C);
    }
    virtual bool IAttribute::SetFromAttribute(void *other)
    {
        IAttribute *o = (IAttribute *)other;
        void *a = o->GetTypeTag();
        void *b = this->GetTypeTag();
        if (b == a)
        {
            void **vt = *(void ***)this;
            void *p = ((Stub *)other)->GetAddress_0xC();
            ((void(__thiscall *)(void *, void *))vt[21])(this, p);
            return true;
        }
        return false;
    }
    virtual void *FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual void *GetMemberName(unsigned int);
    virtual bool vf20();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    // inline: the table has no text; each user emits it (0x00403260 from EclipseGame's object), ICF folds the copies
    virtual ECBase::ECString GetText()
    {
        return ECBase::ECString();
    }
    virtual double GetNumber();
    virtual int GetMemberCount();
    virtual void *CreateMemberIterator();
    virtual Messages::Observable *GetObservable();
    // 0x00895130 copies the named member table.
    Attribute(const Attribute &other);
    virtual void *Set(void *);
    // out of line: SetFromText 0x00413590 copies the map from the address it
    // returns (0x00403C70, this+0xC)
    ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *GetValueAddress();
    // 0x004134C0, __cdecl (SetFromText pops 8): parses the text and assigns the
    // result to *out (self-checked operator=, _Hash::_Copy 0x0040ABF0)
    static void MembersFromString(
        void *text, ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *out);
    void AddNamedMember(const ECBase::ECString &name, IAttribute *member)
    {
        unsigned int id = Crc32Wide(name.c_str(), name.size());
        AddMember(id, member);
        SetMemberName((void *)&name, id);
    }
};
} // namespace SmartData
