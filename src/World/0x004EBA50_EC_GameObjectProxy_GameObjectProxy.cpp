// Candidate for 0x004EBA50 EC::GameObjectProxy::GameObjectProxy.

#pragma auto_inline(off)
namespace EC {
class WDObject;
void Reg(WDObject*);
class WDObject {
public:
    WDObject(int id);
    int id;
    int refs;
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
};

class GameObjectProxy : public WDObject {
public:
    GameObjectProxy(int id);
    virtual ~GameObjectProxy();
    virtual void vf1C();
    virtual void GetTypeName(void* outString);
    int unkC;
};
}

// FUNCTION: 0x004EBA50
EC::GameObjectProxy::GameObjectProxy(int id) : WDObject(id)
{
    unkC = 0;
}

EC::WDObject::WDObject(int id_)
{
    refs = 1;
    id = id_;
}
