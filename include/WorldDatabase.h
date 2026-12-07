#pragma once

#include "ECBase/ECHashMap.h"
#include "EC/WDObject.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include <vector>
class CGameObject;

// The id-to-object table of the world: a hash map (0x28 bytes) plus ECHashMap's
// default key and value, then one id pool per group (0x3C bytes, new at
// CreateInstance 0x004C52E0, constructor 0x004D65A0).
class WorldDatabase : public ECBase::ECHashMap<unsigned int, EC::WDObject *>
{
  public:
    class IdPool
    {
      public:
        IdPool(unsigned int first, unsigned int last) throw(); // 0x004D5920
        void Save(Gff4::BlockRef *writer, unsigned int group); // 0x004D5A20
        void Load(Gff4::BlockRef *saveStruct);                           // 0x004D5CD0
        static int DefineSaveStruct(Gff4::RootedFile *r);      // 0x004D64C0
        int first;                                             // +0x0
        unsigned int last;                                     // +0x4
        unsigned int lastGiven;                                // +0x8
        unsigned char wrapped;                                 // +0xC
        char pad_000D[0x3];
    };

    WorldDatabase();                        // 0x004D65A0
    static void InitHooks();                // 0x005BDCF0 (folded no-op)
    static WorldDatabase *CreateInstance(); // 0x004C52E0
    static void DestroyInstance();          // 0x004C5360
    static WorldDatabase *Get();            // 0x004C5380
    static void DefineSaveStruct(Gff4::Template *templ,
                                 Gff4::RootedFile *registry); // 0x004D6570
    bool AddObjectRef(EC::WDObject *object, int unused);      // 0x004D5950
    // the other arm of FindObject 0x004D5EB0: identical bytes, folded into
    // 0x004D5950 (two call sites there)
    bool AddObjectRefAlt(EC::WDObject *object, int unused);
    void CreateIdPools();                                 // 0x004D59A0
    void WriteToSave(Gff4::BlockRef *saveRef);            // 0x004D5AD0
    void ReadFromSave(Gff4::BlockRef *saveRef);           // 0x004D5D00
    int TakeNextId(int poolIndex);                        // 0x004D5DC0
    bool TakeId(unsigned int id, int group);              // 0x004D5E60
    CGameObject *FindObject(unsigned int id, bool take);         // 0x004D5EB0
    bool GetObjectIds(std::vector<unsigned int> &outIds); // 0x004D5F00
    int AddObjectWithId(EC::WDObject *proxy, int askedId);        // 0x004D6610
    void DeleteAllObjects();                              // 0x004D66A0
    void Reset(bool recreatePools);                       // 0x004D6700
    unsigned int AddObject(unsigned int id, void *obj);   // 0x004D6760
    void ReleaseObjectById(unsigned int id);              // 0x004D67E0
    void ReleaseObjectRef(EC::WDObject **slot);           // 0x004D6840
    void ReleaseObject(EC::WDObject *object, int unused); // 0x004D68A0
    void ReleaseObjectPtr(unsigned int *slot);            // 0x004D68B0

    IdPool *idPoolGroup0; // +0x30
    IdPool *idPoolGroup1; // +0x34
    IdPool *idPoolGroup2; // +0x38
};
