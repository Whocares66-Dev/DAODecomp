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
    GTL::garray<void *> **array = static_cast<GTL::garray<void *> **>(arrayArg);
    if (*array)
    {
        unsigned count = (*array)->size();
        for (unsigned i = 0; i < count; ++i)
        {
            void *entry = (**array)[i];
            if (entry)
            {
                typedef void(__thiscall * Destroy)(void *, unsigned);
                (*(Destroy **)entry)[0](entry, 1);
            }
        }
        (*array)->clear();
        GTL::garray<void *> *p = *array;
        if (p)
        {
            p->~garray();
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
