extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { class ECString { public: bool operator==(const ECString&); int pad[4]; }; template<class T> class ECDynArray; }
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute {
public: T Get(); int pad[4];
};
template<class T, class L, class S, class N> class Attribute<ECBase::ECDynArray<T>, L, S, N> {
public: ECBase::ECDynArray<T>& Get(); int pad[7];
};
}
namespace std { template<class T> class vector { public: int unk0; T* first; T* last; T* end; unsigned size();
    __forceinline unsigned Count() { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) { if (!(i < Count())) _invalid_parameter_noinfo(); return first[i]; }
}; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    int IndexOf(T* value);
    static T s_default;
    __forceinline unsigned Count() { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (i < Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
typedef SmartData::Attribute<int> IntAttr;
typedef SmartData::Attribute<unsigned> UintAttr;
namespace SmartData { bool operator==(IntAttr&, IntAttr&); }
class CCItem {
public:
    int pad0[0xb8/4];
    ECBase::ECString name;
    int pad1[(0x4fc-0xc8)/4];
    IntAttr materialType;
    int pad2[(0x5c0-0x50c)/4];
    UintAttr storeFlag;
    int pad3[4];
    IntAttr damaged;
    int pad4[(0x630-0x5f0)/4];
    SmartData::Attribute<bool> irremovable, indestructible;
    int pad6[4];
    UintAttr abilityId;
    int pad7[4];
    SmartData::Attribute<ECBase::ECDynArray<IntAttr> > properties, propertyPowers;
    bool CanMergeWith(CCItem* other);
};
// FUNCTION: 0x00755A70
bool CCItem::CanMergeWith(CCItem* other)
{
    if (!(name == other->name)) goto fail;
    int t = other->materialType.Get();
    if (materialType.Get() != t) goto fail;
    t = other->abilityId.Get();
    if (abilityId.Get() != t) goto fail;
    t = other->storeFlag.Get();
    if (storeFlag.Get() != t) goto fail;
    t = other->damaged.Get();
    if (damaged.Get() != t) goto fail;
    bool b = other->indestructible.Get();
    if (indestructible.Get() != b) goto fail;
    b = other->irremovable.Get();
    if (irremovable.Get() != b) goto fail;

    bool result = false;
    int count = 0;
    ECBase::ECDynArray<IntAttr>* a = (ECBase::ECDynArray<IntAttr>*)&properties.Get();
    if (a->first == 0) count = 0;
    else count = (int)(a->last - a->first);
    ECBase::ECDynArray<IntAttr>* o = (ECBase::ECDynArray<IntAttr>*)&other->properties.Get();
    int ocount = 0;
    if (o->first == 0) ocount = 0;
    else ocount = (int)(o->last - o->first);
    if (count != ocount) return (volatile bool&)result;

    result = true;
    ECBase::ECDynArray<IntAttr>* thisVec = (ECBase::ECDynArray<IntAttr>*)&properties.Get();
    ECBase::ECDynArray<UintAttr>* otherProps = (ECBase::ECDynArray<UintAttr>*)&other->properties.Get();
    ECBase::ECDynArray<IntAttr>* thisPP = (ECBase::ECDynArray<IntAttr>*)&propertyPowers.Get();
    ECBase::ECDynArray<IntAttr>* otherPP = (ECBase::ECDynArray<IntAttr>*)&other->propertyPowers.Get();
    unsigned int idx = 0;
    if (idx >= thisVec->size()) return (volatile bool&)result;
    while (true) {
        int i = otherProps->IndexOf((UintAttr*)&(*thisVec)[idx]);
        if (i == -1 || !((*thisPP)[idx] == (*otherPP)[i])) { result = false; break; }
        ++idx;
        if (idx >= thisVec->size()) break;
    }
    return (volatile bool&)result;
fail: return false;
}




