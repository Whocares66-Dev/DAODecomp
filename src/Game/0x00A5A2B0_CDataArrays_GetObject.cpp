namespace Core {
template<class T>
class Vector {
public:
    T* VectorAt(unsigned int index);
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
    int unkC;
    Core::Vector<int>* objects;
    int GetObject(unsigned int index);
};

// FUNCTION: 0x00A5A2B0
int CDataArrays::GetObject(unsigned int index)
{
    if (objects && index < objects->Size())
        return *objects->VectorAt(index);
    return -1;
}
