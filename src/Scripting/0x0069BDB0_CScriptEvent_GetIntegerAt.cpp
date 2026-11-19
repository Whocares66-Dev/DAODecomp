namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* At(unsigned int index);
    unsigned int Size() const { return begin ? (unsigned int)(end - begin) : 0; }
    int unk0;
    T* begin;
    T* end;
};
}

class CScriptEvent {
public:
    unsigned int GetIntegerAt(unsigned int index);
    char pad0[0x4c];
    ECBase::ECDynArray<unsigned int>* attachedPointers;
};

// FUNCTION: 0x0069BDB0
unsigned int CScriptEvent::GetIntegerAt(unsigned int index)
{
    ECBase::ECDynArray<unsigned int>* arr = attachedPointers;
    if (arr && index < arr->Size())
        return *arr->At(index);
    return 0;
}
