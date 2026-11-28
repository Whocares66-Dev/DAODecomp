#pragma once

namespace EC
{
class WDObject
{
  public:
    virtual void vf00();                       /* new slot 0, not yet matched */
    virtual void vf04();                       /* new slot 1, not yet matched */
    virtual void vf08();                       /* new slot 2, not yet matched */
    virtual void DecrementRefCount();          // new slot 3, matched, 0x004EBA20
    virtual unsigned vf10();                   /* new slot 4: returns the reference count +0x8 (folded 0x007B51E0,
                                                  called by WorldDatabase::ReleaseObjectById 0x004D67E0) */
    virtual ~WDObject();                       // slot 5, 0x004EBB00
    virtual unsigned vf18();                   /* new slot 6, not yet matched */
    virtual void vf1C();                       /* new slot 7, not yet matched */
    virtual void vf20();                       /* new slot 8, not yet matched */
    virtual bool HasId(int id);                // new slot 9, matched, 0x004EBAB0
    virtual bool IsIdLessThan(void *other);    // new slot 10, matched, 0x004EBAD0
    virtual void GetTypeName(void *outString); // new slot 11, matched, 0x004EBA30
    WDObject(int id);
    int unk4; // +0x4 own, 5 files; also: int id (base-of-matched, 2 files)
    int unk8; // +0x8 own, 5 files; also: int refs (base-of-matched, 2 files)
};
} // namespace EC
