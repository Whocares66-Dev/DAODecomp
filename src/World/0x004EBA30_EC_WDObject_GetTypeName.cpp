namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace EC {
class WDObject {
public:
    WDObject(int id);
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void DecrementRefCount();
    virtual void vf10();
    virtual ~WDObject();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool HasId(int id);
    virtual bool IsIdLessThan(void* other);
    virtual void GetTypeName(void* outString);

    int unk4;
    int unk8;
};
}

// FUNCTION: 0x004EBA30
void EC::WDObject::GetTypeName(void* outString)
{
    ((ECBase::ECString*)outString)->Assign(L"Unknown Type");
}
