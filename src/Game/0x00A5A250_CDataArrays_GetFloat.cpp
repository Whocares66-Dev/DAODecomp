namespace ECBase {
template<class T>
class ECDynArray {
public:
    T* At(unsigned int index);
    int unk0;
    T* begin;
    T* end;
    __forceinline unsigned int Size() const { return begin ? (unsigned int)(end - begin) : 0; }
};
}

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4;
    ECBase::ECDynArray<float>* floats;
    float GetFloat(unsigned int index);
};

// FUNCTION: 0x00A5A250
float CDataArrays::GetFloat(unsigned int index)
{
    if (floats && index < floats->Size())
        return *floats->At(index);
    return 0.0f;
}
