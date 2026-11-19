// Candidate for 0x004EBA70 EC::GameObjectProxy::~GameObjectProxy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class WDObject {
public:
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
    virtual ~GameObjectProxy();
    virtual void vf1C();
    virtual void GetTypeName(void* outString);
};
}

// FUNCTION: 0x004EBA70
EC::GameObjectProxy::~GameObjectProxy()
{
}
