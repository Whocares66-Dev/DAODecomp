#include "PCH/GamePCH.h"
#include "AmbientDialogEntry.h"

// From src/Conversation/0x006FE200_AmbientDialogEntry_AmbientDialogEntry.cpp
// FUNCTION: 0x006FE200
AmbientDialogEntry::AmbientDialogEntry(unsigned int owner, Conversation *conversation, double time)
    : owner(owner), speaker(0xffffffff), listener(0xffffffff), conversation(conversation), timer(0.0f), startTime(time),
      floatyId(-1), revertAnim(false), line(-1), armed(false), projectLoaded(false)
{
}

// From src/Conversation/0x006FE290_AmbientDialogEntry_ReleaseResources.cpp
// FUNCTION: 0x006FE290
AmbientDialogEntry::~AmbientDialogEntry()
{
}

// From src/Conversation/0x006FE2F0_AmbientDialogEntry_IsReady.cpp
// FUNCTION: 0x006FE2F0
bool AmbientDialogEntry::IsReady()
{
    if (armed == false)
    {
        return false;
    }
    if (faceResource.resource != 0)
    {
        int iVar1 = faceResource.State();
        if (iVar1 < 2)
        {
            return false;
        }
        if (3 < iVar1)
        {
            return false;
        }
    }
    if (projectLoaded == false && bankResource.resource != 0)
    {
        int iVar1 = bankResource.State();
        if (iVar1 < 2)
        {
            return false;
        }
        if (3 < iVar1)
        {
            return false;
        }
    }
    return true;
}
