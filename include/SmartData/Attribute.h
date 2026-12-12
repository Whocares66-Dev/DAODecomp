#pragma once
#define DAO_SMARTDATA_ATTRIBUTE_REAL // CGameObject.h: the legacy Attribute
                                     // steps aside
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <sstream>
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
    virtual void AddMember(unsigned int, SmartData::IAttribute *);                                                     \
    virtual void RemoveMember(unsigned int);                                                                           \
    virtual void SetMemberName(const ECBase::ECString *, unsigned int);                                                \
    virtual unsigned int GetMemberId(const ECBase::ECString *);                                                        \
    virtual ECBase::ECString *GetMemberName(unsigned int);                                                             \
    virtual bool vf20();                                                                                               \
    virtual void NotifyObservers();                                                                                    \
    virtual void SetFromText(const ECBase::ECString *);                                                                \
    virtual ECBase::ECString *GetTextInto(ECBase::ECString *);                                                         \
    virtual ECBase::ECString GetText();                                                                                \
    virtual double GetNumber();                                                                                        \
    virtual const int *GetTypeTag();                                                                                   \
    virtual bool SetFromAttribute(SmartData::IAttribute *);                                                            \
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
template <class A> void ArrayFromText(const ECBase::ECString *text, A *array);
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
    ECBase::ECString *GetValueAddress();
    // out of line in the exe, the shared 0x0053CC40 (mov eax, [ecx+0xC]): the
    // string an ExternalStorage attribute points at (Attribute<ECString,
    // NoMemberLookup, ExternalStorage> 0x00696760 SetFromText, 0x00696800
    // GetTextInto)
    ECBase::ECString *Get() const;
    virtual void *FindMember(unsigned int);
    virtual ~Attribute();
    virtual bool HasMember(unsigned int);
    virtual void AddMember(unsigned int, SmartData::IAttribute *);
    virtual void RemoveMember(unsigned int);
    virtual void SetMemberName(const ECBase::ECString *, unsigned int);
    virtual unsigned int GetMemberId(const ECBase::ECString *);
    virtual ECBase::ECString *GetMemberName(unsigned int);
    virtual bool vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(const ECBase::ECString *);
    virtual ECBase::ECString *GetTextInto(ECBase::ECString *);
    virtual ECBase::ECString GetText();
    virtual double GetNumber();
    virtual const int *GetTypeTag();
    virtual bool SetFromAttribute(SmartData::IAttribute *);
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
    virtual unsigned int IAttribute::GetMemberId(const ECBase::ECString *name)
    {
        const ECBase::ECString &s = *(const ECBase::ECString *)name;
        return Crc32Wide(s.c_str(), s.size());
    }
    virtual void IAttribute::NotifyObservers()
    {
        ObserverNotification::TailCallNotifyObservers(this);
    }
    virtual const int *IAttribute::GetTypeTag()
    {
        return IAttribute::GetTypeTag();
    }
    virtual bool IAttribute::SetFromAttribute(SmartData::IAttribute *other)
    {
        IAttribute *o = (IAttribute *)other;
        const int *a = o->GetTypeTag();
        const int *b = this->GetTypeTag();
        if (b == a)
        {
            this->Set(*static_cast<Attribute *>(other)->GetValueAddress());
            return true;
        }
        return false;
    }
    virtual void *FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, SmartData::IAttribute *);
    virtual void RemoveMember(unsigned int);
    virtual void SetMemberName(const ECBase::ECString *, unsigned int);
    virtual ECBase::ECString *GetMemberName(unsigned int);
    virtual bool vf20();
    virtual void SetFromText(const ECBase::ECString *);
    virtual ECBase::ECString *GetTextInto(ECBase::ECString *);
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
    virtual Attribute *Set(const ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > &);
    // out of line: SetFromText 0x00413590 copies the map from the address it
    // returns (0x00403C70, this+0xC)
    ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *GetValueAddress();
    // the address for a change; folded at 0x00403C70 with GetValueAddress:
    // TokenManager::SetObject calls it after checking key presence (0x005C6650)
    inline __declspec(noinline) ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *
    GetValueAddressForChange()
    {
        return &this->value;
    }
    // 0x004134C0, __cdecl (SetFromText pops 8): parses the text and assigns the
    // result to *out (self-checked operator=, _Hash::_Copy 0x0040ABF0)
    static void MembersFromString(
        const ECBase::ECString *text, ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *out);
    void AddNamedMember(const ECBase::ECString &name, IAttribute *member)
    {
        unsigned int id = Crc32Wide(name.c_str(), name.size());
        AddMember(id, member);
        SetMemberName(&name, id);
    }
};
} // namespace SmartData

void __cdecl ParseUIntFromWString(const ECBase::ECString &text, unsigned int *value);
void __cdecl ParseBoolFromWString(const ECBase::ECString *text, bool *out);
void __cdecl FormatBoolToWString(bool *value, ECBase::ECString *out);
// A pointer attribute's text: the address as a number. GetText and GetTextInto pass it Get()'s result; every unit
// that uses one emits it (0x006BF9F0; 0x005C7350 is the copy of the units built with debug information).
template <class T> void IntegerToECString(T value, ECBase::ECString *out)
{
    std::wstringstream stream;
    stream << (unsigned __int64)value;
    out->Assign(stream.str().c_str());
}
class AbilityInstance;
class PRCInstalledContent;
class PRCDownloadingContent;
class PRCOffer;
namespace String
{
void __cdecl TextToInt(const ECBase::ECString &text, int *value);
void __cdecl IntToText(int *value, ECBase::ECString *out);
void __cdecl ToFloat(const ECBase::ECString &text, float *value);
void __cdecl FromFloat(float *value, ECBase::ECString *textOut);
} // namespace String
namespace Convert
{
void StringToUint16(const ECBase::ECString &text, unsigned short *value);
void Uint16ToString(unsigned short *value, ECBase::ECString *outString);
} // namespace Convert

namespace SmartData
{
class SmartObject;
template <class T> void __cdecl StringToValue(const ECBase::ECString &text, T *value);
// A value's text, streamed (<short> 0x004A0770, <unsigned int> 0x004B1A90)
template <class T> void ValueToString(T *value, ECBase::ECString *out)
{
    std::wstringstream stream;
    stream << *value;
    out->Assign(stream.str().c_str());
}
void ConvertBoolFromString(const ECBase::ECString *string, unsigned char *out);
void ConvertBoolToString(const unsigned char *value, ECBase::ECString *outString);

namespace Detail
{
// All 89 Attribute vtables use two distinct read-only tag addresses at
// slot 14. GUIDebugOptions::OnShow compares the pointers. Most getters
// fold to 0x0072A510, while the specializations below and named attributes
// share IAttribute's tag at 0x005C6280.
template <class A> struct AttributeTag
{
    static const int *Get(IAttribute *)
    {
        extern const int DAT_00B190A4;
        return &DAT_00B190A4;
    }
};

struct BaseAttributeTag
{
    static const int *Get(IAttribute *attribute)
    {
        return attribute->IAttribute::GetTypeTag();
    }
};

template <> struct AttributeTag<Attribute<SmartObject *, PointerMemberLookup> > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<bool> > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<int> > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<short> > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<unsigned int> > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<ECBase::ECString> > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<AbilityInstance *, PointerMemberLookup> > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<ECBase::ECDynArray<int> > > : BaseAttributeTag
{
};
template <> struct AttributeTag<Attribute<ECBase::ECDynArray<ECBase::ECString> > > : BaseAttributeTag
{
};
template <>
struct AttributeTag<Attribute<ECBase::ECDynArray<PRCInstalledContent *>, IndexedPointerMemberLookup> >
    : BaseAttributeTag
{
};
template <>
struct AttributeTag<Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, IndexedPointerMemberLookup> >
    : BaseAttributeTag
{
};
template <>
struct AttributeTag<Attribute<ECBase::ECDynArray<PRCOffer *>, IndexedPointerMemberLookup> > : BaseAttributeTag
{
};

template <class T> struct ValueTraits
{
    static double ToNumber(const T &)
    {
        return 0.0;
    }
    static void FromText(const ECBase::ECString *, T *)
    {
    }
    static void ToText(T *, ECBase::ECString *)
    {
    }
};

template <class T> struct ValueTraits<T *>
{
    static double ToNumber(T *)
    {
        return 0.0;
    }
    static void FromText(const ECBase::ECString *, T **)
    {
    }
};

template <> struct ValueTraits<int>
{
    static double ToNumber(int v)
    {
        return static_cast<double>(v);
    }
    static void FromText(const ECBase::ECString *text, int *v)
    {
        String::TextToInt(*text, v);
    }
    static void ToText(int *v, ECBase::ECString *out)
    {
        String::IntToText(v, out);
    }
};

template <> struct ValueTraits<unsigned int>
{
    static double ToNumber(unsigned int v)
    {
        return static_cast<double>(v);
    }
    static void FromText(const ECBase::ECString *text, unsigned int *v)
    {
        ParseUIntFromWString(*text, v);
    }
    static void ToText(unsigned int *v, ECBase::ECString *out)
    {
        SmartData::ValueToString(v, out);
    }
};

template <> struct ValueTraits<float>
{
    static double ToNumber(float v)
    {
        return static_cast<double>(v);
    }
    static void FromText(const ECBase::ECString *text, float *v)
    {
        String::ToFloat(*text, v);
    }
    static void ToText(float *v, ECBase::ECString *out)
    {
        String::FromFloat(v, out);
    }
};

template <> struct ValueTraits<short>
{
    static double ToNumber(short v)
    {
        return static_cast<double>(v);
    }
    static void FromText(const ECBase::ECString *text, short *v)
    {
        SmartData::StringToValue<short>(*text, v);
    }
    static void ToText(short *v, ECBase::ECString *out)
    {
        SmartData::ValueToString<short>(v, out);
    }
};

template <> struct ValueTraits<unsigned short>
{
    static double ToNumber(unsigned short v)
    {
        return static_cast<double>(v);
    }
    static void FromText(const ECBase::ECString *text, unsigned short *v)
    {
        Convert::StringToUint16(*text, v);
    }
    static void ToText(unsigned short *v, ECBase::ECString *out)
    {
        Convert::Uint16ToString(v, out);
    }
};

template <> struct ValueTraits<unsigned char>
{
    static double ToNumber(unsigned char v)
    {
        return static_cast<double>(v);
    }
    static void FromText(const ECBase::ECString *text, unsigned char *v)
    {
        SmartData::ConvertBoolFromString(text, v);
    }
    static void ToText(unsigned char *v, ECBase::ECString *out)
    {
        SmartData::ConvertBoolToString(v, out);
    }
};

template <> struct ValueTraits<bool>
{
    static double ToNumber(bool v)
    {
        return v ? 1.0 : 0.0;
    }
    static void FromText(const ECBase::ECString *text, bool *v)
    {
        ParseBoolFromWString(text, v);
    }
    static void ToText(bool *v, ECBase::ECString *out)
    {
        FormatBoolToWString(v, out);
    }
};

template <template <class> class L, class T> struct LookupQuery
{
    template <class Attr> static bool HasMember(Attr *a, unsigned int id)
    {
        return L<T>::HasMemberPolicy(a->GetValueAddress(), id);
    }
    template <class Attr> static unsigned int GetMemberId(Attr *a, const ECBase::ECString *name)
    {
        return L<T>::GetMemberIdPolicy(a->StoragePtr(), name);
    }
    template <class Attr> static ECBase::ECString *GetMemberName(Attr *a, unsigned int id)
    {
        return a->GetMemberNamePolicy(a->GetValueAddress(), id);
    }
};

template <class T> struct LookupQuery<NoMemberLookup, T>
{
    template <class Attr> static bool HasMember(Attr *, unsigned int)
    {
        return false;
    }
    template <class Attr> static unsigned int GetMemberId(Attr *, const ECBase::ECString *)
    {
        return 0;
    }
    template <class Attr> static ECBase::ECString *GetMemberName(Attr *, unsigned int)
    {
        return &g_emptyString;
    }
};

template <class T> struct LookupQuery<PointerMemberLookup, T *>
{
    template <class Attr> static bool HasMember(Attr *a, unsigned int id)
    {
        T *obj = a->Get();
        if (obj != 0)
        {
            return static_cast<IAttribute *>(obj)->HasMember(id);
        }
        return false;
    }
    template <class Attr> static unsigned int GetMemberId(Attr *a, const ECBase::ECString *name)
    {
        T *obj = a->Get();
        if (obj != 0)
        {
            return static_cast<IAttribute *>(obj)->GetMemberId(name);
        }
        return 0;
    }
    template <class Attr> static ECBase::ECString *GetMemberName(Attr *a, unsigned int id)
    {
        T *obj = a->Get();
        if (obj != 0)
        {
            return static_cast<IAttribute *>(obj)->GetMemberName(id);
        }
        return &g_emptyString;
    }
};

template <class T> struct LookupQuery<IndexedPointerMemberLookup, T *>
{
    template <class Attr> static bool HasMember(Attr *a, unsigned int index)
    {
        T *obj = a->Get();
        const int found =
            obj != 0 ? static_cast<int>(index < static_cast<unsigned int>(IndexedPointerObjectTraits<T>::Count(obj)))
                     : 0;
        bool result;
        *(char *)&result = static_cast<char>(found);
        return result;
    }
    template <class Attr> static unsigned int GetMemberId(Attr *a, const ECBase::ECString *name)
    {
        return IndexedPointerMemberLookup<T *>::GetMemberIdPolicy(a->StoragePtr(), name);
    }
    template <class Attr> static ECBase::ECString *GetMemberName(Attr *a, unsigned int id)
    {
        return a->IndexedPointerMemberLookup<T *>::GetMemberName(a->Get(), id);
    }
};
} // namespace Detail

// Out-of-line primary template member definitions (standard VC8 /Ob1 COMDAT pattern).
template <class T, template <class> class L, template <class> class S, class N>
Attribute<T, L, S, N>::Attribute(const T &val) throw() : S<T>(val)
{
}

template <class T, template <class> class L, template <class> class S, class N>
Attribute<T, L, S, N>::Attribute(const Attribute &other) throw() : S<T>(other.value)
{
}

template <class T, template <class> class L, template <class> class S, class N>
T Attribute<T, L, S, N>::Get() const throw()
{
    __assume(this != 0);
    return static_cast<const S<T> *>(this)->value;
}

template <class T, template <class> class L, template <class> class S, class N>
T *Attribute<T, L, S, N>::GetValueAddress()
{
    __assume(this != 0);
    return &static_cast<S<T> *>(this)->value;
}

template <class T, template <class> class L, template <class> class S, class N>
Attribute<T, L, S, N> &Attribute<T, L, S, N>::operator+=(T amount)
{
    Set(Get() + amount);
    return *this;
}

template <class T, template <class> class L, template <class> class S, class N>
void *Attribute<T, L, S, N>::FindMember(unsigned int id)
{
    return L<T>::FindMemberPolicy(GetValueAddress(), id);
}

template <class T, template <class> class L, template <class> class S, class N> Attribute<T, L, S, N>::~Attribute()
{
}

template <class T, template <class> class L, template <class> class S, class N>
bool Attribute<T, L, S, N>::HasMember(unsigned int id)
{
    return Detail::LookupQuery<L, T>::HasMember(this, id);
}

template <class T, template <class> class L, template <class> class S, class N>
void Attribute<T, L, S, N>::AddMember(unsigned int id, SmartData::IAttribute *member)
{
    L<T>::AddMemberPolicy(GetValueAddress(), id, member);
    NotifyObservers();
}

template <class T, template <class> class L, template <class> class S, class N>
void Attribute<T, L, S, N>::RemoveMember(unsigned int id)
{
    L<T>::RemoveMemberPolicy(GetValueAddress(), id);
    NotifyObservers();
}

template <class T, template <class> class L, template <class> class S, class N>
void Attribute<T, L, S, N>::SetMemberName(const ECBase::ECString *name, unsigned int id)
{
    L<T>::SetMemberNamePolicy(GetValueAddress(), name, id);
}

template <class T, template <class> class L, template <class> class S, class N>
unsigned int Attribute<T, L, S, N>::GetMemberId(const ECBase::ECString *name)
{
    return Detail::LookupQuery<L, T>::GetMemberId(this, name);
}

template <class T, template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<T, L, S, N>::GetMemberName(unsigned int id)
{
    return Detail::LookupQuery<L, T>::GetMemberName(this, id);
}

template <class T, template <class> class L, template <class> class S, class N> bool Attribute<T, L, S, N>::vf20()
{
    return false;
}

template <class T, template <class> class L, template <class> class S, class N>
void Attribute<T, L, S, N>::NotifyObservers()
{
    ObserverNotification::TailCallNotifyObservers(this);
}

namespace Detail
{
// An attribute's text: a value through its type's converter, from a copy (Attribute<unsigned int>::GetTextInto
// 0x004B1BC0); a pointer through IntegerToECString, straight from Get() (0x006BFAE0)
template <class T, template <class> class L, template <class> class S, class N>
inline void WriteText(Attribute<T, L, S, N> &attribute, ECBase::ECString *out)
{
    T value = attribute.Get();
    ValueTraits<T>::ToText(&value, out);
}
template <class T, template <class> class L, template <class> class S, class N>
inline void WriteText(Attribute<T *, L, S, N> &attribute, ECBase::ECString *out)
{
    IntegerToECString(attribute.Get(), out);
}
} // namespace Detail

template <class T, template <class> class L, template <class> class S, class N>
void Attribute<T, L, S, N>::SetFromText(const ECBase::ECString *text)
{
    T val = Get();
    Detail::ValueTraits<T>::FromText(text, &val);
    Set(val);
}

template <class T, template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<T, L, S, N>::GetTextInto(ECBase::ECString *out)
{
    Detail::WriteText(*this, out);
    return out;
}

template <class T, template <class> class L, template <class> class S, class N>
ECBase::ECString Attribute<T, L, S, N>::GetText()
{
    ECBase::ECString result;
    Detail::WriteText(*this, &result);
    return result;
}

template <class T, template <class> class L, template <class> class S, class N>
double Attribute<T, L, S, N>::GetNumber()
{
    return Detail::ValueTraits<T>::ToNumber(Get());
}

template <class T, template <class> class L, template <class> class S, class N>
const int *Attribute<T, L, S, N>::GetTypeTag()
{
    return Detail::AttributeTag<Attribute>::Get(this);
}

template <class T, template <class> class L, template <class> class S, class N>
bool Attribute<T, L, S, N>::SetFromAttribute(SmartData::IAttribute *other)
{
    IAttribute *o = static_cast<IAttribute *>(other);
    if (GetTypeTag() == o->GetTypeTag())
    {
        Set(static_cast<Attribute *>(other)->Get());
        return true;
    }
    return false;
}

template <class T, template <class> class L, template <class> class S, class N>
int Attribute<T, L, S, N>::GetMemberCount()
{
    __assume(this != 0);
    return L<T>::GetMemberCountPolicy(&static_cast<S<T> *>(this)->value);
}

template <class T, template <class> class L, template <class> class S, class N>
void *Attribute<T, L, S, N>::CreateMemberIterator()
{
    __assume(this != 0);
    return L<T>::CreateMemberIteratorPolicy(&static_cast<S<T> *>(this)->value);
}

template <class T, template <class> class L, template <class> class S, class N>
Messages::Observable *Attribute<T, L, S, N>::GetObservable()
{
    __assume(this != 0);
    return static_cast<Messages::Observable *>(this);
}

template <class T, template <class> class L, template <class> class S, class N> void *Attribute<T, L, S, N>::GetOwner()
{
    __assume(this != 0);
    return L<T>::GetOwnerPolicy(&static_cast<S<T> *>(this)->value);
}

template <class T, template <class> class L, template <class> class S, class N>
void Attribute<T, L, S, N>::RefreshData()
{
}

template <class T, template <class> class L, template <class> class S, class N>
Attribute<T, L, S, N> *Attribute<T, L, S, N>::Set(typename AttributeArg<T>::Type newValue)
{
    __assume(this != 0);
    S<T> *storage = static_cast<S<T> *>(this);
    if (storage->value != newValue)
    {
        storage->value = newValue;
        ObserverNotification::TailCallNotifyObservers(this);
    }
    return this;
}

// Out-of-line member definitions for Attribute<ECBase::ECDynArray<E>, L, S, N>.
template <class A> void ArrayFromText(const ECBase::ECString *, A *array)
{
    *array = A(0);
}

template <class E, template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECDynArray<E>, L, S, N>::Attribute(const T &val) : S<T>(val)
{
}

template <class E, template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECDynArray<E>, L, S, N>::Attribute(const Attribute &other) : S<T>(other.value)
{
}

template <class E, template <class> class L, template <class> class S, class N>
ECBase::ECDynArray<E> Attribute<ECBase::ECDynArray<E>, L, S, N>::Get()
{
    return this->value;
}

template <class E, template <class> class L, template <class> class S, class N>
ECBase::ECDynArray<E> *Attribute<ECBase::ECDynArray<E>, L, S, N>::GetValueAddress()
{
    return &this->value;
}

template <class E, template <class> class L, template <class> class S, class N>
ECBase::ECDynArray<E> *Attribute<ECBase::ECDynArray<E>, L, S, N>::GetValueAddressForChange()
{
    return &this->value;
}

template <class E, template <class> class L, template <class> class S, class N>
void *Attribute<ECBase::ECDynArray<E>, L, S, N>::FindMember(unsigned int id)
{
    return L<T>::FindMemberPolicy(GetValueAddress(), id);
}

template <class E, template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECDynArray<E>, L, S, N>::~Attribute()
{
}

template <class E, template <class> class L, template <class> class S, class N>
bool Attribute<ECBase::ECDynArray<E>, L, S, N>::HasMember(unsigned int id)
{
    return L<T>::HasMemberPolicy(GetValueAddress(), id);
}

template <class E, template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECDynArray<E>, L, S, N>::AddMember(unsigned int id, SmartData::IAttribute *member)
{
    L<T>::AddMemberPolicy(GetValueAddress(), id, member);
    NotifyObservers();
}

template <class E, template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECDynArray<E>, L, S, N>::RemoveMember(unsigned int id)
{
    L<T>::RemoveMemberPolicy(GetValueAddress(), id);
    NotifyObservers();
}

template <class E, template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECDynArray<E>, L, S, N>::SetMemberName(const ECBase::ECString *name, unsigned int id)
{
    L<T>::SetMemberNamePolicy(GetValueAddress(), name, id);
}

template <class E, template <class> class L, template <class> class S, class N>
unsigned int Attribute<ECBase::ECDynArray<E>, L, S, N>::GetMemberId(const ECBase::ECString *name)
{
    return L<T>::GetMemberIdPolicy(GetValueAddress(), name);
}

template <class E, template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<ECBase::ECDynArray<E>, L, S, N>::GetMemberName(unsigned int id)
{
    return this->GetMemberNamePolicy(GetValueAddress(), id);
}

template <class E, template <class> class L, template <class> class S, class N>
bool Attribute<ECBase::ECDynArray<E>, L, S, N>::vf20()
{
    return false;
}

template <class E, template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECDynArray<E>, L, S, N>::NotifyObservers()
{
    ObserverNotification::TailCallNotifyObservers(this);
}

template <class E, template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECDynArray<E>, L, S, N>::SetFromText(const ECBase::ECString *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

template <class E, template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<ECBase::ECDynArray<E>, L, S, N>::GetTextInto(ECBase::ECString *out)
{
    return out;
}

template <class E, template <class> class L, template <class> class S, class N>
ECBase::ECString Attribute<ECBase::ECDynArray<E>, L, S, N>::GetText()
{
    return ECBase::ECString();
}

template <class E, template <class> class L, template <class> class S, class N>
double Attribute<ECBase::ECDynArray<E>, L, S, N>::GetNumber()
{
    return 0.0;
}

template <class E, template <class> class L, template <class> class S, class N>
const int *Attribute<ECBase::ECDynArray<E>, L, S, N>::GetTypeTag()
{
    return Detail::AttributeTag<Attribute>::Get(this);
}

template <class E, template <class> class L, template <class> class S, class N>
bool Attribute<ECBase::ECDynArray<E>, L, S, N>::SetFromAttribute(SmartData::IAttribute *other)
{
    IAttribute *o = static_cast<IAttribute *>(other);
    if (GetTypeTag() == o->GetTypeTag())
    {
        Set(*static_cast<Attribute *>(other)->GetValueAddress());
        return true;
    }
    return false;
}

template <class E, template <class> class L, template <class> class S, class N>
int Attribute<ECBase::ECDynArray<E>, L, S, N>::GetMemberCount()
{
    return L<T>::GetMemberCountPolicy(&this->value);
}

template <class E, template <class> class L, template <class> class S, class N>
void *Attribute<ECBase::ECDynArray<E>, L, S, N>::CreateMemberIterator()
{
    return L<T>::CreateMemberIteratorPolicy(&this->value);
}

template <class E, template <class> class L, template <class> class S, class N>
Messages::Observable *Attribute<ECBase::ECDynArray<E>, L, S, N>::GetObservable()
{
    __assume(this != 0);
    return static_cast<Messages::Observable *>(this);
}

template <class E, template <class> class L, template <class> class S, class N>
void *Attribute<ECBase::ECDynArray<E>, L, S, N>::GetOwner()
{
    return L<T>::GetOwnerPolicy(&this->value);
}

template <class E, template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECDynArray<E>, L, S, N>::RefreshData()
{
}

template <class E, template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECDynArray<E>, L, S, N> *Attribute<ECBase::ECDynArray<E>, L, S, N>::Set(
    typename AttributeArg<ECBase::ECDynArray<E> >::Type newValue)
{
    if (this->value != newValue)
    {
        this->value = newValue;
        ObserverNotification::TailCallNotifyObservers(this);
    }
    return this;
}

// Out-of-line member definitions for Attribute<ECBase::ECString, L, S, N>.
template <template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECString, L, S, N>::Attribute(const ECBase::ECString &val) : S<ECBase::ECString>(val)
{
}

template <template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECString, L, S, N>::Attribute(const Attribute &other) : S<ECBase::ECString>(other.value)
{
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<ECBase::ECString, L, S, N>::GetValueAddress()
{
    return this->StoragePtr();
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<ECBase::ECString, L, S, N>::Get() const
{
    return const_cast<ECBase::ECString *>(this->StoragePtr());
}

template <template <class> class L, template <class> class S, class N>
void *Attribute<ECBase::ECString, L, S, N>::FindMember(unsigned int id)
{
    return L<ECBase::ECString>::FindMemberPolicy(this->StoragePtr(), id);
}

template <template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECString, L, S, N>::~Attribute()
{
}

template <template <class> class L, template <class> class S, class N>
bool Attribute<ECBase::ECString, L, S, N>::HasMember(unsigned int id)
{
    return Detail::LookupQuery<L, ECBase::ECString>::HasMember(this, id);
}

template <template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECString, L, S, N>::AddMember(unsigned int id, SmartData::IAttribute *member)
{
    L<ECBase::ECString>::AddMemberPolicy(this->StoragePtr(), id, member);
    NotifyObservers();
}

template <template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECString, L, S, N>::RemoveMember(unsigned int id)
{
    L<ECBase::ECString>::RemoveMemberPolicy(this->StoragePtr(), id);
    NotifyObservers();
}

template <template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECString, L, S, N>::SetMemberName(const ECBase::ECString *name, unsigned int id)
{
    L<ECBase::ECString>::SetMemberNamePolicy(this->StoragePtr(), name, id);
}

template <template <class> class L, template <class> class S, class N>
unsigned int Attribute<ECBase::ECString, L, S, N>::GetMemberId(const ECBase::ECString *name)
{
    return Detail::LookupQuery<L, ECBase::ECString>::GetMemberId(this, name);
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<ECBase::ECString, L, S, N>::GetMemberName(unsigned int id)
{
    return Detail::LookupQuery<L, ECBase::ECString>::GetMemberName(this, id);
}

template <template <class> class L, template <class> class S, class N> bool Attribute<ECBase::ECString, L, S, N>::vf20()
{
    return false;
}

template <template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECString, L, S, N>::NotifyObservers()
{
    ObserverNotification::TailCallNotifyObservers(this);
}

template <template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECString, L, S, N>::SetFromText(const ECBase::ECString *text)
{
    ECBase::ECString local(*GetValueAddress());
    local = *text;
    Set(local);
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<ECBase::ECString, L, S, N>::GetTextInto(ECBase::ECString *out)
{
    *out = *GetValueAddress();
    return out;
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString Attribute<ECBase::ECString, L, S, N>::GetText()
{
    ECBase::ECString result;
    result = *GetValueAddress();
    return result;
}

template <template <class> class L, template <class> class S, class N>
double Attribute<ECBase::ECString, L, S, N>::GetNumber()
{
    return 0.0;
}

template <template <class> class L, template <class> class S, class N>
const int *Attribute<ECBase::ECString, L, S, N>::GetTypeTag()
{
    return Detail::AttributeTag<Attribute>::Get(this);
}

template <template <class> class L, template <class> class S, class N>
bool Attribute<ECBase::ECString, L, S, N>::SetFromAttribute(SmartData::IAttribute *other)
{
    IAttribute *o = static_cast<IAttribute *>(other);
    if (GetTypeTag() == o->GetTypeTag())
    {
        Set(*static_cast<Attribute *>(other)->GetValueAddress());
        return true;
    }
    return false;
}

template <template <class> class L, template <class> class S, class N>
int Attribute<ECBase::ECString, L, S, N>::GetMemberCount()
{
    return L<ECBase::ECString>::GetMemberCountPolicy(this->StoragePtr());
}

template <template <class> class L, template <class> class S, class N>
void *Attribute<ECBase::ECString, L, S, N>::CreateMemberIterator()
{
    return L<ECBase::ECString>::CreateMemberIteratorPolicy(this->StoragePtr());
}

template <template <class> class L, template <class> class S, class N>
Messages::Observable *Attribute<ECBase::ECString, L, S, N>::GetObservable()
{
    __assume(this != 0);
    return static_cast<Messages::Observable *>(this);
}

template <template <class> class L, template <class> class S, class N>
void *Attribute<ECBase::ECString, L, S, N>::GetOwner()
{
    return L<ECBase::ECString>::GetOwnerPolicy(this->StoragePtr());
}

template <template <class> class L, template <class> class S, class N>
void Attribute<ECBase::ECString, L, S, N>::RefreshData()
{
}

template <template <class> class L, template <class> class S, class N>
Attribute<ECBase::ECString, L, S, N> *Attribute<ECBase::ECString, L, S, N>::Set(const ECBase::ECString &text)
{
    ECBase::ECString *dst = this->StoragePtr();
    if (*dst != &text)
    {
        *dst = text;
        ObserverNotification::TailCallNotifyObservers(this);
    }
    return this;
}

// GetText at 0x004A1D90 calls Get out of line. VC8 needs its body visible in every
// unit that emits the short attribute vtable to generate the same register allocation.
template <>
inline __declspec(noinline) short Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification>::Get() const
    throw()
{
    return value;
}

// Explicit specialization declarations for builtin-type custom policies defined in src/Data/.
template <> const int *Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification>::GetTypeTag();
template <> ECBase::ECString Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification>::GetText();
template <> ECBase::ECString Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>::GetText();
template <> ECBase::ECString Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification>::GetText();

template <>
void *Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::FindMember(unsigned int);
template <>
bool Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::HasMember(unsigned int);
template <>
void Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::AddMember(unsigned int,
                                                                                                     SmartData::IAttribute *);
template <>
void Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::RemoveMember(unsigned int);
template <>
void Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::SetMemberName(const ECBase::ECString *,
                                                                                                         unsigned int);
template <>
unsigned int Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::GetMemberId(const ECBase::ECString *);
template <>
ECBase::ECString *Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::GetMemberName(unsigned int);
template <>
ECBase::ECString Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::GetText();
template <> int Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::GetMemberCount();
template <>
void *Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::CreateMemberIterator();
template <> void *Attribute<unsigned int, ObjectIDMemberLookup, InternalStorage, ObserverNotification>::GetOwner();

template <>
void *Attribute<unsigned int, ExplicitObjectIDMemberLookup, InternalStorage, ObserverNotification>::FindMember(
    unsigned int);
template <>
bool Attribute<unsigned int, ExplicitObjectIDMemberLookup, InternalStorage, ObserverNotification>::HasMember(
    unsigned int);
template <>
ECBase::ECString *Attribute<unsigned int, ExplicitObjectIDMemberLookup, InternalStorage, ObserverNotification>::GetMemberName(
    unsigned int);

template <> float Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::Get() const throw();
template <> inline float *Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetValueAddress()
{
    return 0;
}
template <>
Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification> *Attribute<float, NoMemberLookup, CustomStorage,
                                                                                 ObserverNotification>::Set(float);
template <> void Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::SetFromText(const ECBase::ECString *);
template <> ECBase::ECString *Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetTextInto(ECBase::ECString *);
template <> ECBase::ECString Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetText();
template <> double Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetNumber();
template <> bool Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::SetFromAttribute(SmartData::IAttribute *);
template <> bool Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::HasMember(unsigned int);
template <> unsigned int Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetMemberId(const ECBase::ECString *);
template <> ECBase::ECString *Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetMemberName(unsigned int);
template <> int Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetMemberCount();
template <> void *Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::CreateMemberIterator();
template <> void *Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetOwner();
} // namespace SmartData

// Registers a member under a name (its CRC is the key).
__forceinline void RegisterNamedMember(SmartData::IAttribute *owner, const ECBase::ECString &name,
                                       SmartData::IAttribute *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    owner->AddMember(key, member);
    owner->SetMemberName(&name, key);
}

namespace SmartData
{
// ContentManager.cpp (0x004A98A0) compares the stored strings.
template <> bool operator==(const Attribute<ECBase::ECString> &a, const Attribute<ECBase::ECString> &b);
} // namespace SmartData

// CClientOptions.cpp (0x005E3560).
template <> ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >::ECDynArray(unsigned int count);
