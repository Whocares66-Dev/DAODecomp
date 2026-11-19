namespace DADM {
class MessageEntry;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
};

template<> class ECDynArray<DADM::MessageEntry*> {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    DADM::MessageEntry*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
    DADM::MessageEntry** first;
    DADM::MessageEntry** last;
    static void* s_default;
};
}

// FUNCTION: 0x004A5720
void* ECBase::ECDynArray<DADM::MessageEntry*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &s_default;
}
