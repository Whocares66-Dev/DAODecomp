// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"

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
