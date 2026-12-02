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

// FUNCTION: 0x009AE890
GFxASCharacter *GFxIMEManager::HandleFocus(GFxMovieView *pmovie, GFxASCharacter *poldFocusedItem,
                                           GFxASCharacter *pnewFocusingItem, GFxASCharacter *ptopMostItem)
{
    if (IsMovieActive(pmovie))
    {
        if (poldFocusedItem && poldFocusedItem->GetObjectType() == GASObjectInterface::Object_TextField)
        {
            if (!pnewFocusingItem)
            {
                // Nothing takes the focus: a click on one of the IME movies keeps it on the text field.
                if (ptopMostItem)
                {
                    GFxString path;
                    ptopMostItem->GetAbsolutePath(&path);
                    if (IsCandidateList(path))
                        return poldFocusedItem;
                    if (IsStatusWindow(path))
                        return poldFocusedItem;
                    if (IsLangBar(path))
                        return poldFocusedItem;
                }
                DoFinalize();
            }
            else
            {
                if (pnewFocusingItem->GetObjectType() == GASObjectInterface::Object_TextField)
                {
                }
                DoFinalize();
            }
        }
        EnableIME(pnewFocusingItem && pnewFocusingItem->GetObjectType() == GASObjectInterface::Object_TextField &&
                  static_cast<GASTextField *>(pnewFocusingItem)->IsIMEEnabled());
    }
    return pnewFocusingItem;
}
