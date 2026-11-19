namespace SmartData {
struct Attribute {
    int pad[4];
};
}

namespace std {
template<class T> struct vector {
    void* operator=(void* other);
};
}

namespace ECBase {
template<class T> class ECDynArray {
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
    void* operator=(void* other);
};
}

// FUNCTION: 0x006F1250
void* ECBase::ECDynArray<SmartData::Attribute>::operator=(void* other)
{
    ((std::vector<SmartData::Attribute>*)this)->operator=(other);
    return this;
}
