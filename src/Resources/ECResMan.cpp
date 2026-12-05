#include "PCH/ResourcesPCH.h"
#include "ECResMan.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include "Graphics/ISceneInstance.h"
#include <vector>
#include "ECResMan/ResMan.h"
#include "ECResMan/DirectorySource.h"
#include "ECResMan/ErfSource.h"
#include "ECResMan/RIMSource.h"
#include "EclipseGame.h"
#include "CClientOptions.h"

extern ECBase::ECString g_emptyString;

#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"

#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "GdaStore.h"
#include "CRules.h"
#include "CSAreaList.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "TexManager/TextureManager.h"

extern CRules *g_rules;

extern Eclipse::IGraphicsInternal *g_graphics;

static __forceinline void CopyOrientation(Quaternion &out, const Quaternion &orientation)
{
    out.x = orientation.x;
    out.y = orientation.y;
    out.z = orientation.z;
    out.w = orientation.w;
}

std::vector<ECBase::ECString> g_resourceSourceSkipNames;

extern CClientOptions *g_ClientOptions;

static __forceinline void AddNamedSource(const ECBase::ECString &name, unsigned flag, int priority, void *skip, int p6)
{
    ECResMan::Manager()->AddSource(&name, flag, priority, skip, 0, p6, 0);
}

// From src/Resources/0x004E6EE0_ECResMan_GetFileExtension.cpp
// FUNCTION: 0x004E6EE0
ECBase::ECString ECResMan::GetFileExtension(ECBase::ECString *path)
{
    int idx = path->rfind(L'.');
    if (idx != -1)
    {
        return path->CheckedSubstring(idx + 1, -1);
    }
    return g_emptyString;
}

// This call site passes the module in ECX. The shared implementation uses only
// the stack argument.
typedef unsigned char(__thiscall *ReloadModelFn)(CCModule *, void *);
