#pragma once

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CDataArrays.h"
namespace Gff4 { class BlockRef; }

class CGameEffect;
class CResGFF;

// A script event: the typed values a script reads with GETEVENT* (0x50 bytes;
// ScriptCommand::EVENT allocates it, the constructor 0x0069BAC0). vftable
// 0x00B0F12C: the deleting destructor 0x0069CA90, then CDataArrays' Equals and
// NotEquals (CScriptEvent::Equals is a separate non-virtual function that also
// compares the three header words).
class CScriptEvent : public CDataArrays
{
  public:
    CScriptEvent();                                          // 0x0069BAC0
    CScriptEvent(const CDataArrays &dataArrays);             // 0x0069BB30
    CScriptEvent(const CScriptEvent &other);                 // 0x0069CB10
    virtual ~CScriptEvent();                                 // 0x0069C720
    CScriptEvent &operator=(const CScriptEvent &source);     // 0x00702650
    static void InitStaticOnce();                            // 0x0069BAA0
    int Equals(const CScriptEvent *other);                           // 0x0069BBA0
    int WriteToResGFF(CResGFF *resGff, unsigned int *structId);  // 0x0069BC60
    int ReadFromResGFF(CResGFF *resGff, unsigned int *structId); // 0x0069BCD0
    // Returns attachedPointers->At(index) (an attached CGameEffect *, not an
    // integer); named GetIntegerAt to match DAOAddressLibrary (0x0069bdb0)
    // until renamed to GetAttachedEffect there.
    CGameEffect *GetIntegerAt(unsigned int index);       // 0x0069BDB0
    void WriteToSave(Gff4::BlockRef *handle);                      // 0x0069BF70
    ECBase::ECString *GetResource(unsigned int index);               // 0x0069C0F0
    static unsigned int DefineSaveStruct(Gff4::RootedFile *context); // 0x0069CCA0
    int ReadFromSave(Gff4::BlockRef *readerPtr);                   // 0x0069CDC0
    void ForScript_SetEventResource(unsigned int index,
                                    ECBase::ECString *value); // 0x0069CF90
    void GrowEffectList(unsigned int count);                  // 0x0069D050
    void SetEffect(unsigned int index, CGameEffect *effect);  // 0x0069D120

    int type;                   // +0x20
    unsigned int creator;       // +0x24
    unsigned int target;        // +0x28
    ECBase::ECString ownScript; // +0x2C
    struct ResourceName : public ECBase::ECString
    {
        ResourceName()
        {
        }
        explicit ResourceName(const ECBase::ECString &value) : ECString(value)
        {
        }
        using ECBase::ECString::operator=;
    };
    ECBase::ECDynArray<ResourceName> *resourceNames; // +0x48 (s_default 0x00C35388)
    ECBase::ECDynArray<void *> *attachedPointers;    // +0x4C
};
