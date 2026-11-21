extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class EffectGUIInfo {
public:
    int pad0[0x58 / 4];
    SmartData::Attribute unk58;
};

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;

    unsigned size();

    __forceinline unsigned inline_size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }

    __forceinline T& operator[](unsigned index) {
        if (!(index < inline_size()))
            _invalid_parameter_noinfo();
        return first[index];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline T& operator[](unsigned index) {
        if (index < this->inline_size())
            return std::vector<T>::operator[](index);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

// FUNCTION: 0x006AD2A0
EffectGUIInfo* __cdecl FindInListByAttribute0x58(
    int id, ECBase::ECDynArray<EffectGUIInfo*>* list)
{
    for (unsigned i = 0; i < list->size(); ++i) {
        if ((*list)[i]->unk58.Get() == id)
            return (*list)[i];
    }
    return 0;
}
