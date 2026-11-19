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

    int id;
    int refs;
};

class TypedObject {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void GetTypeName(void* outString);
};

class GameObjectProxy : public WDObject {
public:
    GameObjectProxy(int id);
    virtual ~GameObjectProxy();
    virtual void vf1C();
    virtual void GetTypeName(void* outString);
    TypedObject* unkC;
};
}

// FUNCTION: 0x004EBA80
void EC::GameObjectProxy::GetTypeName(void* outString)
{
    if (unkC != 0) {
        unkC->GetTypeName(outString);
        return;
    }
    ((ECBase::ECString*)outString)->Assign(L"No Game Object on Proxy");
}
