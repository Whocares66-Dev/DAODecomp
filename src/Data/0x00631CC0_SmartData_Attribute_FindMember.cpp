struct Stub {
    void* GetAddress_0xC();
};

void __cdecl _invalid_parameter_noinfo();

class CCCreature {};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
extern int g_nullAttribute;

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    void* FindMember(unsigned int token);
};
}

// FUNCTION: 0x00631CC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<CCCreature*>* arr = (ECBase::ECDynArray<CCCreature*>*)((Stub*)this)->GetAddress_0xC();
    if (token < arr->size())
    {
        CCCreature*& element = (*arr)[token];
        if (element != 0)
        {
            return (void*)((char*)element + 0x34);
        }
        return (void*)0;
    }
    return (void*)&SmartData::g_nullAttribute;
}
