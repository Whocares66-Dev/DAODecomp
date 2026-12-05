// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxCharacter.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0097B320
GFxCharacterHandle::~GFxCharacterHandle()
{
}

// Shared ICF stub (0x0097B350).
// FUNCTION: 0x0097B350
void GFxCharacterHandle::ReleaseCharacter()
{
    pCharacter = 0;
}

// FUNCTION: 0x0097B360
GFxASCharacter *GFxCharacterHandle::ResolveCharacter(GFxMovieRoot *proot) const
{
    if (pCharacter)
        return pCharacter;
    return proot->FindTarget(NamePath);
}

// FUNCTION: 0x0097B880
GFxCharacterHandle::GFxCharacterHandle(const GASString &name, GFxASCharacter *parent, GFxASCharacter *character)
    : Name(name), NamePath(name.GetManager()->CreateEmptyString())
{
    pCharacter = character;
    RefCount = 1;
    GFxString path;
    if (parent)
    {
        parent->GetAbsolutePath(&path);
        path += ".";
    }
    path += Name.ToCStr();
    NamePath = name.GetManager()->CreateString(path);
}

// FUNCTION: 0x0097B950
void GFxCharacterHandle::ChangeName(const GASString &name, GFxASCharacter *parent)
{
    Name = name;
    GFxString path;
    if (parent)
    {
        parent->GetAbsolutePath(&path);
        path += ".";
    }
    path += Name.ToCStr();
    NamePath = name.GetManager()->CreateString(path);
}
