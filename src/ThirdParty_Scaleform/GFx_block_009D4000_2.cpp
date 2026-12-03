// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFilterDesc.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxFontCompactor.h"
#include <math.h>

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

        if (((UInt)GetKeyboardLayout(0) & 0xFFFF) == 0x0412)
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

// FUNCTION: 0x009D6830
GFxDisplayContext::~GFxDisplayContext()
{
}

// FUNCTION: 0x009D6AB0 GFxFilterDesc::operator=
static void Emit_GFxFilterDesc_Assign(GFxFilterDesc *dst, const GFxFilterDesc &src)
{
    *dst = src;
}
__declspec(selectany) void (*keep_GFxFilterDesc_Assign)(GFxFilterDesc *,
                                                        const GFxFilterDesc &) = Emit_GFxFilterDesc_Assign;

static __forceinline UInt8 GFx_ReadFixed16As44(GFxStream *pin)
{
    UInt32 v = pin->ReadU32();
    UInt32 hi = v >> 16;
    if (hi > 15)
        hi = 15;
    return UInt8(((v >> 12) & 0xf) | (hi << 4));
}

static __forceinline UInt8 GFx_ReadFixed8As44(GFxStream *pin)
{
    UInt16 v = pin->ReadU16();
    UInt32 hi = v >> 8;
    if (hi > 15)
        hi = 15;
    return UInt8(((v >> 4) & 0xf) | (hi << 4));
}

static __forceinline UInt8 GFx_ReadFilterFlags(GFxStream *pin)
{
    UInt8 b = pin->ReadU8();
    UInt8 f = 0;
    if (b & 0x40)
        f |= GFxFilterDesc::KnockOut;
    if (!(b & 0x20))
        f |= GFxFilterDesc::HideObject;
    if ((b & 0x0f) > 1)
        f |= GFxFilterDesc::FineBlur;
    return f;
}

static __forceinline Float GFx_ReadFixed(GFxStream *pin)
{
    return Float(SInt32(pin->ReadU32()) * (1.0 / 65536.0));
}

// FUNCTION: 0x009D6AF0
UInt GFx_LoadFilters(GFxStream *pin, GFxFilterDesc *pfilters)
{
    UInt8 numFilters = pin->ReadU8();
    pin->LogParse("  filter count: %d\n", numFilters);
    UInt count = 0;

    if (numFilters)
    {
        GFxFilterDesc *pcur = pfilters;
        while (numFilters--)
        {
            UInt code = pin->ReadU8();
            GFxFilterDesc filter;
            filter.Clear();
            filter.Flags = UInt8(code);

            UInt skip = 0;
            switch (code)
            {
            case GFxFilterDesc::Filter_DropShadow:
                pin->ReadRgba(&filter.Color);
                filter.BlurX = GFx_ReadFixed16As44(pin);
                filter.BlurY = GFx_ReadFixed16As44(pin);
                {
                    Float angle = Float(Double(GFx_ReadFixed(pin)) * 1800.0 / 3.1415927410125732);
                    filter.Angle = SInt16(fmod(Double(angle), 3600.0));
                    Float dist = GFx_ReadFixed(pin);
                    filter.Distance = SInt16(Double(dist) * 20.0);
                }
                filter.Strength = GFx_ReadFixed8As44(pin);
                filter.Flags |= GFx_ReadFilterFlags(pin);
                if (pfilters && count < GFxFilterDesc::MaxFilters)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case GFxFilterDesc::Filter_Blur:
                filter.BlurX = GFx_ReadFixed16As44(pin);
                filter.BlurY = GFx_ReadFixed16As44(pin);
                {
                    UInt8 b = pin->ReadU8();
                    filter.Flags |= ((b & 0xf8) > 8) ? GFxFilterDesc::FineBlur : 0;
                }
                if (pfilters && count < GFxFilterDesc::MaxFilters)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case GFxFilterDesc::Filter_Glow:
                pin->ReadRgba(&filter.Color);
                filter.BlurX = GFx_ReadFixed16As44(pin);
                filter.BlurY = GFx_ReadFixed16As44(pin);
                filter.Strength = GFx_ReadFixed8As44(pin);
                filter.Flags |= GFx_ReadFilterFlags(pin);
                if (pfilters && count < GFxFilterDesc::MaxFilters)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case GFxFilterDesc::Filter_Bevel:
                skip = 27;
                break;
            case GFxFilterDesc::Filter_GradientGlow:
                skip = pin->ReadU8() * 5 + 19;
                break;
            case GFxFilterDesc::Filter_Convolution: {
                UInt mx = pin->ReadU8();
                UInt my = pin->ReadU8();
                skip = mx * my * 4 + 13;
                break;
            }
            case GFxFilterDesc::Filter_AdjustColor:
                skip = 80;
                break;
            case GFxFilterDesc::Filter_GradientBevel:
                skip = pin->ReadU8() * 5 + 19;
                break;
            default:
                pin->LogParse("Unknown filter code %d\n", code);
                break;
            }
            while (skip--)
                pin->ReadU8();
        }
    }
    return count;
}

static __forceinline UInt GFx_SkipSInt15(UInt x)
{
    UByte b = (UByte)x;
    if (b & 1)
        return 2;
    return 1;
}

template <>
__declspec(noalias) UInt GFxPathDataDecoder<GFxFontCompactor::ContainerType>::ReadUInt30(UInt pos, UInt *v) const;

// FUNCTION: 0x009D75A0
UInt __fastcall FUN_009D75A0(GFxFontCompactor *self, void *, UInt pos)
{
    GFxPathDataDecoder<GFxFontCompactor::ContainerType> &decoder = self->Decoder;
    UInt count, value;
    UByte rawEdge[12];
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadUInt15(pos, &count);
    if (count)
    {
        struct BlockAccess
        {
            UInt size, numBlocks, maxBlocks;
            UByte **blocks;
        };
        UByte **pages = reinterpret_cast<const BlockAccess *>(decoder.Data)->blocks;
        do
        {
            --count;
            pos += GFx_SkipSInt15(pages[pos >> 12][pos & 0xfff]);
            pos += GFx_SkipSInt15(pages[pos >> 12][pos & 0xfff]);
            pos += decoder.ReadUInt30(pos, &value);
            if (!(value & 1))
            {
                value >>= 1;
                while (value--)
                    pos += decoder.ReadRawEdge(pos, rawEdge);
            }
        } while (count);
    }
    return pos;
}
