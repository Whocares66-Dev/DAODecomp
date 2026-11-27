// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
#include "gfx/GFxString.h"
#include "gfx/GFxFontManager.h"

typedef GASObject::WatchpointHash::container WatchpointHashContainer;
typedef GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor> WatchpointHashNode;
template<> void GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::operator=(const GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_ref&);
template<> GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>::ghashset_entry(const GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>&);

struct GFxFontSearchPathInfo {
    int Indent;
    GFxString Info;
};

static void __declspec(noinline) FUN_0099E1B0(GFxFontSearchPathInfo* pinfo, const GFxString& line) {
    if (pinfo) {
        GFxString indent("   ");
        for (int i = 0; i < pinfo->Indent; ++i)
            pinfo->Info += indent;
        pinfo->Info += line + "\n";
    }
}

// Appends a C-string line to font search path info by wrapping it in GFxString.

// From src/ThirdParty_Scaleform/0x0099E250_FUN_0099E250.cpp
// FUNCTION: 0x0099E250
static void __declspec(noinline) FUN_0099E250(GFxFontSearchPathInfo* pinfo, const char* line) {
    FUN_0099E1B0(pinfo, GFxString(line));
}

void EmitCall(GFxFontSearchPathInfo* pinfo, const char* line) {
    FUN_0099E250(pinfo, line);
}

// From src/ThirdParty_Scaleform/0x0099E9A0_FUN_0099E9A0.cpp
// FUNCTION: 0x0099E9A0 std::ghash_set::const_iterator::operator++
template void GTL::ghash_set<GFxFontManager::NodePtr, GFxFontManager::NodePtrHashOp>::const_iterator::operator++();

// From src/ThirdParty_Scaleform/0x0099E9F0_FUN_0099E9F0.cpp
// FUNCTION: 0x0099E9F0 std::ghash_set::remove_alt
template void GTL::ghash_set<GFxFontManager::NodePtr, GFxFontManager::NodePtrHashOp>::remove_alt<GFxFontHandle*>(GFxFontHandle* const&);
