#pragma once
#include <windows.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ResRef.h"

class CResRef;
// Resources.h's own declarations stay out: CResLST.h needs only its Resources member.
#pragma push_macro("DAO_ADOPT_AREA_LOAD_TYPES")
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_ADOPT_AREA_LOAD_TYPES
#endif
#include "CResLST.h"
#pragma pop_macro("DAO_ADOPT_AREA_LOAD_TYPES")

class CCArea;
#pragma pack(push, 1)
class CResRef {
public:
    char data[65];
    __forceinline operator ResRef*() { return reinterpret_cast<ResRef*>(this); }
    // Resource references use the implicit bytewise copy constructor.
    __forceinline CResRef(const char* s) { FromCString(s); }
    CResRef CopyLowered(const ResRef&);
    void* FromCString(const char*);
    CResRef SetFromWString(const ECBase::ECString&);
};
#pragma pack(pop)

// 0xE0 bytes (CCModule::CreateAreaList 0x005FE19F); constructor 0x006FBE50.
class CSAreaList : public CResLST {
public:
    CSAreaList(CResRef name);
    virtual ~CSAreaList(); // vtable slot 0
    __forceinline void* GetLoadedData() const { return reinterpret_cast<void*>(CResGFF::unk5C); }
    __declspec(property(get=GetLoadedData)) void* unk5C;
    // 0x48 bytes (UpdateStep divides the span by 0x48)
    struct Entry {
        unsigned id;
        ResRef ref;
        __forceinline Entry() : id(-1) {}
        __forceinline Entry& operator=(const Entry& rhs) {
            id = rhs.id;
            reinterpret_cast<CResRef*>(&ref)->CopyLowered(rhs.ref);
            return *this;
        }
    };
    unsigned GetEntryCount();
    void RunPRCScripts();
    int WriteNextAreaToSave();
    void RestoreStateOnAreas();
    int UpdateStep();
    CCArea* GetAreaById(unsigned);
    void* GetAreaByIndex(int);
    unsigned FindArea(ECBase::ECString*);
    int FindAreaIndexById(unsigned);
    int LoadAreas();
    void PrepareSaveStructs();
    int CollectPRCScripts();
    int ReadAreas(void*);
    __forceinline ResRef GetResRef() const { return ref68; }
    ECBase::ECDynArray<Entry> entries;               // +0xB4, count constructor 0x006FBD80
    int updateCursor;                                // +0xC4
    int buildCursor;                                 // +0xC8
    ECBase::ECDynArray<ECBase::ECString> prcScripts; // +0xCC, count constructor 0x0040D670
    unsigned char prcScriptsRan;                     // +0xDC
};
// out of line in the exe (0x005FE590): the checked element pointer, or the static default
template<> void* ECBase::ECDynArray<CSAreaList::Entry>::At(unsigned int n);
// the entry vector's resize(n) (0x006FBE10) and cleanup (_Tidy, folded with vector<void*>'s 0x0046C760) are calls;
// ~CSAreaList calls that _Tidy directly with no exception state of its own, so the array's destructor is inline here
namespace std {
template<> void vector<CSAreaList::Entry>::resize(size_type count);
template<> void vector<CSAreaList::Entry>::_Tidy() throw();
}
template<> inline ECBase::ECDynArray<CSAreaList::Entry>::~ECDynArray() {}

typedef char CSAreaList_size[sizeof(CSAreaList)==0xe0?1:-1];
