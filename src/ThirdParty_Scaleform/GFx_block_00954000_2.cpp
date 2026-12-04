// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFile.h"
#include "gfx/GFxPlayerImpl.h"
#include <new>

// From src/ThirdParty_Scaleform/0x00955B90_FUN_00955B90.cpp
// FUNCTION: 0x00955B90 std::ghash<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::get
typedef GTL::ghash_node<GASString, GFxMovieRoot::InvokeAliasInfo, GASStringHashFunctor> InvokeAliasNode;
template GFxMovieRoot::InvokeAliasInfo *GTL::ghash<
    GASString, GFxMovieRoot::InvokeAliasInfo, GASStringHashFunctor, InvokeAliasNode,
    GTL::ghashset_entry<InvokeAliasNode, InvokeAliasNode::node_hashf> >::get(const GASString &);

// Processes a LoadVars queue entry, reads the file, and applies the variables.
// From src/ThirdParty_Scaleform/0x00956640_FUN_00956640.cpp
// FUNCTION: 0x00956640
#pragma inline_depth(1)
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
        ploc->~LocationInfo();
    }
    LoadVars(original, pls, data, fileLen);
}
#pragma inline_depth()
