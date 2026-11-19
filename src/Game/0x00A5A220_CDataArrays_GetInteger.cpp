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
    ECBase::ECDynArray<int>* integers;
    int GetInteger(unsigned int index);
};

// FUNCTION: 0x00A5A220
int CDataArrays::GetInteger(unsigned int index)
{
    if (integers && index < integers->Size())
        return *integers->At(index);
    return 0;
}
