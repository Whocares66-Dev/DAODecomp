extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);

    __forceinline unsigned int size() const
    {
        if (first)
            return static_cast<unsigned int>(last - first);
        return 0;
    }

    __forceinline T& operator[](unsigned int index)
    {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }

    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count);

    __forceinline T& operator[](unsigned int index)
    {
        if (index < this->size())
            return std::vector<T>::operator[](index);
        return s_default;
    }

    static T s_default;
};
}

class CDataArrays {
public:
    virtual ~CDataArrays();
    int unk4[7];
};

class CGameEffect;
class CScriptEvent : public CDataArrays {
public:
    void SetEffect(unsigned int index, CGameEffect* effect);
    void GrowEffectList(unsigned int count);

    int type;
    unsigned int creator;
    unsigned int target;
    int pad2C[7];
    void* resourceNames;
    ECBase::ECDynArray<void*>* attachedPointers;
};

// FUNCTION: 0x0069D120
void CScriptEvent::SetEffect(unsigned int index, CGameEffect* effect)
{
    if (!attachedPointers)
        attachedPointers = new ECBase::ECDynArray<void*>(0);

    ECBase::ECDynArray<void*>* effects = attachedPointers;
    if (effects) {
        if (index >= effects->size())
            GrowEffectList(index + 1);

        // The first checked lookup accounts for the unused size calculation.
        (void)(*attachedPointers)[index];
        (*attachedPointers)[index] = effect;
    }
}
