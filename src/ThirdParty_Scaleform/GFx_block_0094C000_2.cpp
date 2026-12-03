// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

// Destroys the entries and frees their array and its storage.
// From src/ThirdParty_Scaleform/0x0094D0E0_FUN_0094D0E0.cpp
// FUNCTION: 0x0094D0E0
void FUN_0094D0E0(void *arrayArg)
{
    GArrayDataBase<void *> **array = static_cast<GArrayDataBase<void *> **>(arrayArg);
    if (*array)
    {
        unsigned count = (*array)->Size;
        for (unsigned i = 0; i < count; ++i)
        {
            void *entry = (*array)->Data[i];
            if (entry)
            {
                typedef void(__thiscall * Destroy)(void *, unsigned);
                (*(Destroy **)entry)[0](entry, 1);
            }
        }
        GArrayDataBase<void *> *p = *array;
        unsigned cap = p->Capacity;
        unsigned flags = cap >> 30;
        p->Size = 0;
        if (!(flags ? (((unsigned char)(flags >> 1) & 1) && ((cap & 0x3fffffff) > 0) || (flags & 1)) : false))
        {
            p->Capacity = cap & 0xc0000000;
            if (p->Data)
                GMemory::Free(p->Data);
            p->Data = 0;
        }
        p = *array;
        if (p)
        {
            p->Clear();
            GMemory::Free(p);
        }
        *array = 0;
    }
}

// Resolves a target path through the level-0 movie's AS environment.
// From src/ThirdParty_Scaleform/0x0094D400_FUN_0094D400.cpp
// FUNCTION: 0x0094D400
GFxASCharacter *GFxMovieRoot::FindTarget(const GASString &path) const
{
    if (!pLevel0Movie)
        return 0;
    return pLevel0Movie->GetASEnvironment()->FindTarget(path, 0);
}
