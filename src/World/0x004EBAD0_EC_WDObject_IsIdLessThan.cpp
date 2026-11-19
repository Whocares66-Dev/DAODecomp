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
    virtual unsigned vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool HasId(int id);
    virtual bool IsIdLessThan(void* other);
    virtual void GetTypeName(void* outString);

    int unk4;
    int unk8;
};
}

// FUNCTION: 0x004EBAD0
bool EC::WDObject::IsIdLessThan(void* other)
{
    unsigned otherKey = ((WDObject*)other)->vf18();
    unsigned myKey = vf18();
    return myKey < otherKey;
}
