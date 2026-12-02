// The original translation unit of the object 0x007B1740..0x007B1970 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGen.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"

namespace CharGen
{
wchar_t *s_rimNames[2] = {L"chargen.rim", L"chargentexturepack.gpu.rim"};

unsigned int s_rimCount = 2;

} // namespace CharGen

// The resource manager's pointer APIs receive a string for the duration of the
// call.
static __forceinline ECBase::ECString *RimNameArgument(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "LocString.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <windows.h>
#include "C2DASource.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h" // verified class header (tools/adopt.py)
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "ECBase/ECDynArray.h"
#include "GUI/HighlightInfo.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

template <> void std::vector<GUI::HighlightInfo *>::_Tidy() throw();

template <> ECBase::ECDynArray<GUI::HighlightInfo *>::ECDynArray(unsigned int);

template <>
ECBase::ECDynArray<GUI::HighlightInfo *> &ECBase::ECDynArray<GUI::HighlightInfo *>::operator=(
    const ECBase::ECDynArray<GUI::HighlightInfo *> &);

namespace CharGen
{
extern wchar_t *s_rimNames[2];

extern unsigned s_rimCount;

void ReleaseRims();

} // namespace CharGen

#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/Field.h"

void __cdecl _invalid_parameter_noinfo();

struct FlatRefLocal
{
    int v[4];
};

void _invalid_parameter_noinfo();

// FUNCTION: 0x007B1740
void CharGen::PreloadRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->LoadRim(RimNameArgument(s_rimNames[i]), false, 0, 0, -1, -1, -1);
    }
}

// FUNCTION: 0x007B17E0
void CharGen::WaitForRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        int state;
        do
        {
            state = ECResMan::Manager()->GetRimLoadState(RimNameArgument(s_rimNames[i]));
        } while (state == 1);
    }
}

// From src/GUI/0x0051C580_Gui_Get2DACellAsString.cpp
// Candidate for 0x0051C580 Gui_Get2DACellAsString.

// From src/GUI/0x0051F110_ReplaceDesignerTags.cpp
// CRules embeds an abbreviated C2DASource declaration.
extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;

ECBase::ECString ExpandDesignerTag(const ECBase::ECString &tag);

// Keep the character-search call out of line while inlining the public
// accessors below.
#pragma inline_depth(0)

__forceinline unsigned FindTagEnd(const ECBase::ECString *s, unsigned i)
{
    return s->find(L'>', i);
}

#pragma inline_depth(8)

// From src/GUI/0x007C9C40_GetFullMapScene.cpp
// Candidate for 0x007C9C40 GetFullMapScene. Check: python tools/daocheck.py
// <this file>

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x007B1880
void CharGen::ReleaseRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->ReleaseRim(static_cast<const ECBase::ECString &>(s_rimNames[i]));
    }
}

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int mode);

// From src/GUI/0x0072B750_GUI_TournamentScoreboardEntry_TournamentScoreboardEntry.cpp
#include "GUI/TournamentScoreboardEntry.h"
#include "ECFileAccess/Aliases.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"

static __forceinline const ECBase::ECString &FindFileAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

// From src/Resources/0x007B1910_Gff4_FlatRef_GetFieldRefById.cpp
// FUNCTION: 0x007B1910
void *Gff4::FlatRef::GetFieldRefById(FieldRef *out, unsigned int key)
{
    int buf[4];
    void *field = ((TemplateView *)GetTemplateView(buf))->FindFieldById(key);
    GetFieldRef(out, field);
    return out;
}
