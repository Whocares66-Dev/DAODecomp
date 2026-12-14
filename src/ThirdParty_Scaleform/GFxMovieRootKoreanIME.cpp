// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxIMEManager.h"

// FUNCTION: 0x009D64C0
UInt GFxMovieRoot::HandleKoreanIME(const GFxIMEEvent &imeEvent)
{
    if (!Imm32Dll.IsAvailable())
    {
        UInt32 errCode = Imm32Dll.GetErrorCode();
        if (errCode)
        {
            GFxLog *plog = GetLog();
            if (plog)
                plog->LogError("Error: IMM32.DLL is not available, error code = 0x%X\n", errCode);
            Imm32Dll.ResetErrorCode();
        }
        return HE_NotHandled;
    }

    if (imeEvent.IMEEvtType != GFxIMEEvent::IME_PreProcessKeyboard)
    {
        const GFxIMEWin32Event &winEvt = static_cast<const GFxIMEWin32Event &>(imeEvent);
        HWND hWND = (HWND)winEvt.hWND;

        if (((UInt)GetKeyboardLayout(0) & 0xFFFF) == MAKELANGID(LANG_KOREAN, SUBLANG_KOREAN))
        {
            switch (winEvt.Message)
            {
            case WM_IME_ENDCOMPOSITION: {
                GPtr<GFxASCharacter> pfocusedChar = GetFocusedCharacter();
                if (pfocusedChar && pfocusedChar->GetObjectType() == GASObjectInterface::Object_TextField)
                {
                    GPtr<GFxEditTextCharacter> ptextField = static_cast<GFxEditTextCharacter *>(pfocusedChar.GetPtr());
                    if (ptextField->IsIMEEnabled())
                    {
                        ptextField->SetWideCursor(false);
                        ptextField->ClearCompositionString();
                    }
                }
                return HE_NoDefaultAction;
            }
            case WM_IME_STARTCOMPOSITION: {
                GPtr<GFxASCharacter> pfocusedChar = GetFocusedCharacter();
                if (pfocusedChar && pfocusedChar->GetObjectType() == GASObjectInterface::Object_TextField)
                {
                    GPtr<GFxEditTextCharacter> ptextField = static_cast<GFxEditTextCharacter *>(pfocusedChar.GetPtr());
                    if (ptextField->IsIMEEnabled())
                    {
                        ptextField->ReplaceText(L"", ptextField->GetBeginIndex(), ptextField->GetEndIndex());
                        ptextField->CreateCompositionString();
                    }
                }
                return HE_NoDefaultAction;
            }
            case WM_IME_COMPOSITION: {
                GPtr<GFxASCharacter> pfocusedChar = GetFocusedCharacter();
                if (pfocusedChar && pfocusedChar->GetObjectType() == GASObjectInterface::Object_TextField)
                {
                    GPtr<GFxEditTextCharacter> ptextField = static_cast<GFxEditTextCharacter *>(pfocusedChar.GetPtr());
                    if (ptextField->IsIMEEnabled())
                    {
                        UPInt wp = winEvt.WParam;
                        UPInt lp = winEvt.LParam;
                        if (lp & GCS_RESULTSTR)
                        {
                            HIMC hIMC = Imm32Dll.ImmGetContext(hWND);
                            DWORD dwSize = Imm32Dll.ImmGetCompositionStringW(hIMC, GCS_RESULTSTR, NULL, 0);
                            wchar_t lpstr[20];
                            LONG res = Imm32Dll.ImmGetCompositionStringW(hIMC, GCS_RESULTSTR, lpstr, dwSize);
                            if (res != IMM_ERROR_NODATA && res != IMM_ERROR_GENERAL)
                            {
                                lpstr[dwSize / sizeof(wchar_t)] = 0;
                                ptextField->SetWideCursor(false);
                            }
                            Imm32Dll.ImmReleaseContext(hWND, hIMC);
                            ptextField->CommitCompositionString(lpstr);
                        }
                        if ((lp & CS_INSERTCHAR) && (lp & CS_NOMOVECARET))
                        {
                            wchar_t lpstr[2];
                            lpstr[0] = (wchar_t)wp;
                            lpstr[1] = 0;
                            ptextField->SetWideCursor(true);
                            UPInt caretPos = ptextField->GetCaretIndex();
                            ptextField->SetCompositionStringPosition(caretPos);
                            ptextField->SetCompositionStringText(lpstr, 1);
                            ptextField->SetCursorInCompositionString(0);
                        }
                    }
                }
                return HE_NoDefaultAction;
            }
            case WM_IME_CHAR:
                return HE_NoDefaultAction;
            }
        }
    }
    return HE_NotHandled;
}
