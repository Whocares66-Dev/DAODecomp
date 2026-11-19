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
    int unk8;
    ECBase::ECDynArray<int>* flags;
    int GetFlag(unsigned int index);
};

// FUNCTION: 0x00A5A280
int CDataArrays::GetFlag(unsigned int index)
{
    if (flags && index < flags->Size())
        return *flags->At(index);
    return 0;
}
