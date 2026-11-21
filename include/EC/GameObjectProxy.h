#pragma once
#pragma auto_inline(off)

namespace EC {
class TypedObject;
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
    TypedObject* unkC;
};
}
