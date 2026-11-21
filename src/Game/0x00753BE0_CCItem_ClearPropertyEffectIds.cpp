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
        Range r = {this->first, std::vector<T>::size()};
        return r;
    }
    __forceinline unsigned size() const { return range().count; }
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
    ECBase::ECDynArray<int> propertyVfxIds;
    void ClearPropertyEffectIds();
};

// FUNCTION: 0x00753BE0
void CCItem::ClearPropertyEffectIds()
{
    for (unsigned i = 0; i < propertyEffectIds.size(); ++i) {
        propertyEffectIds[i] = -1;
        propertyVfxIds[i] = -1;
    }
}

