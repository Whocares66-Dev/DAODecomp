#pragma once
void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    const T& operator[](unsigned int i) const {
        if (i < size()) {
            if (!(i < size())) {
                _invalid_parameter_noinfo();
            }
            return *(first + i);
        }
        return s_default;
    }
};
}

namespace SmartData {
class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl();
    virtual void MoveNext() = 0;
    virtual int IsValid() = 0;
    virtual unsigned int GetKey() = 0;
    virtual void* GetValue() = 0;
};
}


class AbilityInstance;
class TlkString;
namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup;
class PointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute { public: int unk0[4]; };
template<class L, class S, class N> class Attribute<ECBase::ECString,L,S,N> { public: int unk0[10]; };
template<class L, class S, class N> class Attribute<TlkString,L,S,N> { public: int unk0[13]; };
typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> StringAttribute;
typedef ECBase::ECDynArray<StringAttribute> StringArray;
typedef Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> IntAttribute;
typedef ECBase::ECDynArray<IntAttribute> IntArray;
typedef Attribute<AbilityInstance*, PointerMemberLookup, InternalStorage, ObserverNotification> AbilityAttribute;
typedef ECBase::ECDynArray<AbilityAttribute> AbilityArray;
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> BoolAttribute;
typedef ECBase::ECDynArray<BoolAttribute> BoolArray;
typedef Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> TlkAttribute;
typedef ECBase::ECDynArray<TlkAttribute> TlkArray;
typedef Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> UIntAttribute;
typedef ECBase::ECDynArray<UIntAttribute> UIntArray;
typedef Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> FloatAttribute;
typedef ECBase::ECDynArray<FloatAttribute> FloatArray;
typedef Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification> ShortAttribute;
typedef ECBase::ECDynArray<ShortAttribute> ShortArray;
template<class T> class ArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    ArrayMemberIteratorImpl() {}
    virtual void MoveNext() { ++index; }
    virtual int IsValid();
    virtual unsigned int GetKey() { return index; }
    virtual void* GetValue();
    T* container;
    int index;
};
}
typedef SmartData::ShortArray Arr;
