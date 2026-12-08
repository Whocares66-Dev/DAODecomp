#pragma once
#include "ECBase/ECDynArray.h"
#include "AddInRecord.h"
#include "AddInXmlEntry.h"

class TiXmlElement;
class TiXmlNode;
class TiXmlAttribute;

class AddInsManager : public ECBase::ECDynArray<AddInRecord>
{
  public:
    // LoadAddIns preserves these AddInRecord fields while it rebuilds the arrays.
    struct AddInEntry
    {
        ECBase::ECString uid;
        int moduleMountRefCount;
        int rootSourceMountCount;
        int textureQuality;
        unsigned char changed;
        unsigned char coreMounted;
        unsigned char moduleMounted;
        bool hasBeenSeen;

        AddInEntry()
        {
            moduleMountRefCount = 0;
            changed = 1;
            rootSourceMountCount = 0;
            textureQuality = 0;
            coreMounted = 0;
            moduleMounted = 0;
            hasBeenSeen = false;
        }
    };

    AddInsManager();  // 0x005F8FD0
    // Writes each record whose byte +0x15D is set (and, when +0x15E is set, +0x15F too) into the save's root struct
    // list 0x3E86, its strings under the ids 0x4024..; returns 1, also when there is no save or no list.
    int WriteToSave(); // 0x005F03D0, plain ret
    ~AddInsManager(); // 0x005F8AF0
    bool AddFolderSource(const ECBase::ECString &addInName, const ECBase::ECString &subfolder, int priority,
                         bool flag);                              // 0x005ECB30
    bool ReleaseFolderSource(const ECBase::ECString &addInName);  // 0x005ECF00
    bool MarkAddInsXmlDirty();                                    // 0x005EDB10
    bool TryLock();                                               // 0x005EDB20
    void Unlock();                                                // 0x005EDB40
    void SetTextureQualitySources(int quality);                   // 0x005EE270
    bool IsEnabled(const ECBase::ECString *uid);                        // 0x005EF260
    bool HasPrerequisites(const ECBase::ECString &uid);           // 0x005F0950
    void MarkAddInSeen(ECBase::ECString *uid, bool quiet);        // 0x005F10B0
    void ClearAddInSeenFlags();                                   // 0x005F1280
    void ResolveAddInImageName(int index);                        // 0x005F1350
    ECBase::ECString ReadLocalizedText(const TiXmlElement *node); // 0x005F1530
    int ClassifyAddInFiles(ECBase::ECDynArray<ECBase::ECString> *out1, ECBase::ECDynArray<ECBase::ECString> *out2,
                           ECBase::ECDynArray<ECBase::ECString> *out3,
                           ECBase::ECDynArray<ECBase::ECString> *out4); // 0x005F5B10
    bool ApplyChanges();                                                // 0x005F4610
    template <class T> void VectorClear(bool freeStorage);              // 0x005F8ED0 (<AddInXmlEntry>)
    void ReleaseAllResources();                                         // 0x005F9070
    void EnableAddIn(const ECBase::ECString &name, unsigned char recurse,
                     unsigned char noApply); // 0x005F5F40
    void Disable(const ECBase::ECString &name, unsigned char recurse,
                 unsigned char noApply);                 // 0x005F6190
    bool ContainsAddInRecord(const AddInRecord &record); // 0x005F18A0
    int IndexOfAddInRecord(const AddInRecord &record);   // 0x005F1910
    AddInRecord *Find(const ECBase::ECString &key);      // 0x005EF3A0
    void FindAddInFolder(const ECBase::ECString &name, bool *a, bool *b,
                         bool *c); // 0x005F0A90
    bool SetModuleTalkTable(const ECBase::ECString *name, int a,
                            bool b);                         // 0x005ED030
    bool IsModuleAddInEnabled(const ECBase::ECString &name); // 0x005EF0B0
    int MountResources(const ECBase::ECString &moduleName,
                       bool mount); // 0x005EF460
    void CollectEnabledAddInNames(const ECBase::ECString &filter, unsigned char decorate,
                                  std::vector<ECBase::ECString> &names); // 0x005F33F0
    void ParsePrereqItem(const TiXmlAttribute *attribute,
                         const TiXmlElement *element);         // 0x005F3690
    void ParsePrereqItemWithStrref(TiXmlAttribute *attribute); // 0x005F38C0
    bool ParseAddInItem(const TiXmlNode *node);                // 0x005F65C0
    bool ParseAddInItemWithStrref(TiXmlNode *node);            // 0x005F6C30
    bool LoadAddIns();                                         // 0x005FA760
    bool SaveAddInsXml();                                      // 0x005FA090
    void ToAddInRecord(AddInRecord *out);                      // 0x005F3AB0
    void ResetWorkingEntry();                                  // 0x005F1BC0
    void WriteAddInsXmlIfDirty();                              // 0x005FA730
    bool IsComplete();                                         // 0x005EE150
    bool AddParsedEntry();                                     // 0x005FA590
    bool CreateDefaultAddInsXml(); // 0x005F16C0 (the one caller, EclipseGame::LoadAddInsXml 0x00402CE0)

    ECBase::ECDynArray<AddInRecord> records10;   // +0x10
    ECBase::ECDynArray<AddInXmlEntry> entries20; // +0x20
    AddInXmlEntry entry30;                       // +0x30 (size 0x2C4)
    bool hasCompletedAddInLoad;                  // +0x2F4
    bool isAddInsXmlDirty;                       // +0x2F5
    char pad2F6[2];
    void *addInsXmlMutex; // +0x2F8
};
