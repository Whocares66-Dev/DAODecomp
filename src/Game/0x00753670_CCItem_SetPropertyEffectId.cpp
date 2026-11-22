extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const {
        return first ? static_cast<unsigned>(last - first) : 0;
    }
    
    __forceinline T& operator[](unsigned index) {
        if (index >= size())
            _invalid_parameter_noinfo();
        return first[index];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    struct Range {
        T* begin;
        unsigned count;
    };
    __forceinline Range range() const {
        Range r = {this->first, this->size()};
        return r;
    }
    __forceinline T& operator[](unsigned index) {
        Range r = range();
        if (index < r.count) return std::vector<T>::operator[](index);
        return s_default;
    }
};
}

class CCItem {
public:
    int pad0[0x6b8 / 4];
    ECBase::ECDynArray<int> propertyEffectIds;
    void SetPropertyEffectId(unsigned index, int effectId);
};

// FUNCTION: 0x00753670
void CCItem::SetPropertyEffectId(unsigned index, int effectId)
{
    propertyEffectIds[index] = effectId;
}

