#pragma once
#include <windows.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CResRef.h"
#include "ResRef.h"
// Resources.h's own declarations stay out: CResLST.h needs only its Resources
// member.
#pragma push_macro("DAO_ADOPT_AREA_LOAD_TYPES")
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_ADOPT_AREA_LOAD_TYPES
#endif
#include "CResLST.h"
#pragma pop_macro("DAO_ADOPT_AREA_LOAD_TYPES")

class CCArea;

// 0xE0 bytes (CCModule::CreateAreaList 0x005FE19F); constructor 0x006FBE50.
class CSAreaList : public CResLST
{
  public:
    CSAreaList(ResRef name);
    virtual ~CSAreaList(); // vtable slot 0
    // 0x48 bytes (UpdateStep divides the span by 0x48)
    struct Entry
    {
        unsigned id;
        ResRef ref;
        __forceinline Entry() : id(-1)
        {
        }
        __forceinline Entry &operator=(const Entry &rhs)
        {
            id = rhs.id;
            ref.CopyLowered(rhs.ref);
            return *this;
        }
    };
    unsigned GetEntryCount();
    void RunPRCScripts();
    int WriteNextAreaToSave();
    void RestoreStateOnAreas();
    int UpdateStep();
    CCArea *GetAreaById(unsigned);
    CCArea *GetAreaByIndex(int);
    CCArea *FindArea(ECBase::ECString *);
    int FindAreaIndexById(unsigned);
    int LoadAreas();
    void PrepareSaveStructs();
    int CollectPRCScripts();
    // Both callers push 1 (0x006C80AA, 0x006C8C45). ReadAreas ignores the argument and returns with ret 4.
    int ReadAreas(int);
    __forceinline ResRef GetResRef() const
    {
        return ref68;
    }
    ECBase::ECDynArray<Entry> entries;               // +0xB4, count constructor 0x006FBD80
    int updateCursor;                                // +0xC4
    int buildCursor;                                 // +0xC8
    ECBase::ECDynArray<ECBase::ECString> prcScripts; // +0xCC, count constructor 0x0040D670
    unsigned char prcScriptsRan;                     // +0xDC
};
// the entry vector's resize(n) (0x006FBE10) is a call; its destructor is
// ECDynArray.h's out-of-line one, which folds with vector<void*>::_Tidy
// 0x0046C760
