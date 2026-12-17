#pragma once

namespace ECBase
{
class ECString;
}

namespace EC
{
class GameObjectProxy;
class WDObject
{
  public:
    virtual void vf00();                                   /* new slot 0, not yet matched */
    virtual void SetId(unsigned int id);                   // slot 1, folded setter 0x00837BF0
    virtual void IncrementRefCount();                      // slot 2, folded increment 0x007268B0
    virtual void DecrementRefCount();                      // new slot 3, matched, 0x004EBA20
    virtual unsigned GetRefCount();                        // slot 4, folded getter 0x007B51E0
    virtual ~WDObject();                                   // slot 5, 0x004EBB00
    virtual unsigned GetId();                              // slot 6, folded getter 0x00A222A0
    virtual GameObjectProxy *AsGameObjectProxy();          // slot 7
    virtual int vf20();                                    /* new slot 8, not yet matched */
    virtual bool HasId(int id);                            // new slot 9, matched, 0x004EBAB0
    virtual bool IsIdLessThan(WDObject *other);            // new slot 10, matched, 0x004EBAD0
    virtual void GetTypeName(ECBase::ECString *outString); // new slot 11, matched, 0x004EBA30
    WDObject(int id);
    int objectId;          // +0x4
    unsigned int refCount; // +0x8
};
} // namespace EC
