// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"

class GFxIMEManagerImpl : public GNewOverrideBase
{
  public:
    GFxMovieRoot *pMovie;
};

#pragma inline_depth(0)
// FUNCTION: 0x009AEA70
bool GFxIMEManager::IsTextFieldFocused(GFxASCharacter *ptextfield) const
{
    if (pImpl->pMovie)
    {
        GPtr<GFxASCharacter> pfocusedCh = pImpl->pMovie->GetFocusedCharacter();
        return (pfocusedCh && pfocusedCh->GetObjectType() == GASObjectInterface::Object_TextField &&
                static_cast<GASTextField *>(pfocusedCh.GetPtr())->IsIMEEnabled() && pfocusedCh == ptextfield);
    }
    return false;
}
#pragma inline_depth()

// Forwards IME status window acquisition to FUN_009AED90.
// FUNCTION: 0x009AF210
bool GFxIMEManager::FUN_009AF210()
{
    return FUN_009AED90();
}

// FUNCTION: 0x009AE9F0 GFxMovieRoot::GetFocusedCharacter
