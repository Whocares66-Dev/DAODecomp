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
    virtual int vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool HasId(int id);
    virtual bool IsIdLessThan(void* other);
    virtual void GetTypeName(void* outString);

    int unk4;
    int unk8;
};
}

// FUNCTION: 0x004EBAB0
bool EC::WDObject::HasId(int id)
{
    return vf18() == id;
}
