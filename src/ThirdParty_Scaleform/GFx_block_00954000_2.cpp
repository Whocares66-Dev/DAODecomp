// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFile.h"
#include "gfx/GFxPlayerImpl.h"
#include <new>

void __fastcall FUN_00913500(GFxURLBuilder::LocationInfo *);

struct GFxHash28Header
{
    int Count;
    UInt Mask;
};

struct GFxHash28Table
{
    GFxHash28Header *Data;
    int FindIndexCore(void *key, UInt mask); // 0x009520E0
    void *Get(void *key);
};

// From src/ThirdParty_Scaleform/0x00955B90_FUN_00955B90.cpp
// FUNCTION: 0x00955B90
void *GFxHash28Table::Get(void *key)
{
    GFxHash28Header *data = Data;
    if (data != 0)
    {
        int index = FindIndexCore(key, *(UInt *)((*(int **)key) + 4) & data->Mask);
        if (index >= 0)
        {
            void *entry = (char *)data + 0xc + index * 0x1c;
            if (entry != 0)
                return (char *)entry + 4;
        }
    }
    return 0;
}

// Processes a LoadVars queue entry, reads the file, and applies the variables.
// From src/ThirdParty_Scaleform/0x00956640_FUN_00956640.cpp
// FUNCTION: 0x00956640
void GFxMovieRoot::ProcessLoadVars(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path)
{
    GFxString data;
    GFxLoadQueueEntry *original = (GFxLoadQueueEntry *volatile &)pentry;
    SInt fileLen = 0;
    if (original->URL.GetLength())
    {
        UInt locStorage[sizeof(GFxURLBuilder::LocationInfo) / sizeof(UInt)];
        GFxURLBuilder::LocationInfo *ploc =
            ::new (locStorage) GFxURLBuilder::LocationInfo(GFxURLBuilder::File_LoadVars, original->URL, level0Path);
        {
            GFxString fileName;
            pls->BuildURL(&fileName, *ploc);
            GPtr<GFile> pfile = *pls->OpenFile(fileName.ToCStr());
            if (pfile)
            {
                if (original->LoadVarsHolder.GetType() == GASValue::OBJECT)
                {
                    if (!GFx_ReadLoadVariables(pfile, &data, &fileLen))
                        original->LoadVarsHolder.DropRefs();
                }
                else
                    GFx_ReadLoadVariables(pfile, &data, &fileLen);
            }
        }
        FUN_00913500(ploc);
    }
    LoadVars(original, pls, data, fileLen);
}
