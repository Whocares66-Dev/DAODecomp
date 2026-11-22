namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    ECDynArray(const ECDynArray& source);
    static void __cdecl ClearAndFree(int unused, ECDynArray* self);
};
}
namespace SmartData {
class ObjectIDArrayMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(const T& value);
    T* GetAddress_0xC();
    void SetFromText(void* text);
};
}
// FUNCTION: 0x006354E0
template<>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<unsigned int> local(*GetAddress_0xC());
    ECBase::ECDynArray<unsigned int>::ClearAndFree((int)text, &local);
    Set(local);
}
