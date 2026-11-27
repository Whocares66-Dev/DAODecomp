// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/Text/GFxTextEditorKit.h"
#include "gfx/GFxFontManager.h"

template<> template<> void GFxTextDocView::FontCache::container::add<GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> > >(const GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >&);
extern GFxFontHandle* __fastcall FUN_0099E950(GFxFontManager*);

// FUNCTION: 0x00990AC0
void GFxTextDocView::OnDocumentChanged(UInt notifyMaskArg)
{
    if (notifyMaskArg & GFxTextDocView::ViewNotify_SignificantMask)
    SetCompleteReformatReq();
    else
    SetReformatReq();
}

// FUNCTION: 0x009910E0
void GFxTextDocView::OnDocumentParagraphRemoving(const GFxTextParagraph& araArg)
{

    GFxTextLineBuffer::Iterator linesItVar = LineBuffer.Begin();
    for(bool foundVar = false; !linesItVar.IsFinished(); ++linesItVar)
    {
        GFxTextLineBuffer::Line& curLineVar = *linesItVar;
        if (araArg.GetId() == curLineVar.GetParagraphId())
        {
            foundVar = true;
            curLineVar.SetTextPos(~0u);
        }
        else if (foundVar)
        break;
    }
    SetReformatReq();
}

// FUNCTION: 0x009940B0
GFxTextHighlighter* GFxTextDocView::CreateHighlighterManager()
{
    if (!pHighlight)
        pHighlight = new HighlightDesc;
    return &pHighlight->HighlightManager;
}

// FUNCTION: 0x00994170
void GFxTextDocView::SetSelection(UPInt startPos, UPInt endPos)
{
    BeginSelection = startPos;
    EndSelection = endPos;

    if (!pHighlight)
        pHighlight = new HighlightDesc;
    if (endPos < startPos)
    {
        UPInt t = endPos;
        endPos = startPos;
        startPos = t;
    }
    GFxTextHighlightDesc* pdesc = GetSelectionHighlighterDesc();
    GASSERT(pdesc);

    UPInt newLen = endPos - startPos;
    if (pdesc->StartPos != startPos || pdesc->Length != newLen)
    {
        pdesc->StartPos = startPos;
        pdesc->Length = newLen;

        pHighlight->Invalidate();
    }
}

// FUNCTION: 0x009942A0 std::ghash_set::add
template void GFxTextDocView::FontCache::container::add<GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> > >(const GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >&, size_t);

// FUNCTION: 0x00994400
GFxTextDocView::~GFxTextDocView()
{
    Close();
    ClearImageSubstitutor();
    delete pHighlight;
}

// FUNCTION: 0x009948E0
GFxFontHandle* GFxTextDocView::FindFont(FindFontInfo* pfontInfo)
{
    GASSERT(pfontInfo);
    GASSERT(pfontInfo->pCurrentFormat);

    if (!pfontInfo->pCurrentFont || !pfontInfo->pPrevFormat ||
        !pfontInfo->pCurrentFormat->IsFontSame(*pfontInfo->pPrevFormat))
    {
        GPtr<GFxFontHandle>* pcachedFont = (pfontInfo->pFontCache) ? pfontInfo->pFontCache->get(pfontInfo->pCurrentFormat) : NULL;
        if (pcachedFont)
        {
            pfontInfo->pCurrentFont = *pcachedFont;
        }
        else
        {
            if (pfontInfo->pCurrentFormat->IsFontHandleSet())
            {
                pfontInfo->pCurrentFont = pfontInfo->pCurrentFormat->GetFontHandle();
            }
            else
            {
                GFxFontManager* pfontMgr = GetFontManager();
                if (pfontInfo->pCurrentFormat->IsFontListSet())
                {
                    pfontInfo->pCurrentFont = *pfontMgr->CreateFontHandle(
                        pfontInfo->pCurrentFormat->GetFontList().ToCStr(),
                        pfontInfo->pCurrentFormat->IsBold(),
                        pfontInfo->pCurrentFormat->IsItalic(),
                        DoesUseDeviceFont(),
                        !pfontInfo->pCurrentFormat->IsSingleFontNameSet(),
                        NULL);
                }
                if (!pfontInfo->pCurrentFont)
                {
                    if (!(RTFlags & RTFlags_FontErrorDetected) && pLog)
                    {
                        GFxFontManager::FontSearchPathInfo searchInfo(1);
                        GPtr<GFxFontHandle> pfont = *pfontMgr->CreateFontHandle(
                            pfontInfo->pCurrentFormat->GetFontList().ToCStr(),
                            pfontInfo->pCurrentFormat->IsBold(),
                            pfontInfo->pCurrentFormat->IsItalic(),
                            DoesUseDeviceFont(),
                            !pfontInfo->pCurrentFormat->IsSingleFontNameSet(),
                            &searchInfo);
                        GFxString path = (pDocumentListener) ? pDocumentListener->GetCharacterPath() : GFxString();
                        pLog->LogError("Missing font \"%s\" in \"%s\". Search log:\n%s",
                                       pfontInfo->pCurrentFormat->GetFontList().ToCStr(),
                                       path.ToCStr(),
                                       searchInfo.Info.ToCStr());
                        RTFlags |= RTFlags_FontErrorDetected;
                    }
                    pfontInfo->pCurrentFont = *FUN_0099E950(pfontMgr);
                }
            }

            if (pfontInfo->pFontCache)
                pfontInfo->pFontCache->set(pfontInfo->pCurrentFormat, pfontInfo->pCurrentFont);
        }
    }

    pfontInfo->pPrevFormat = pfontInfo->pCurrentFormat;
    return pfontInfo->pCurrentFont;
}

// FUNCTION: 0x00998530
GFxTextDocView::GFxTextDocView(GFxTextAllocator* allocatorVar, GFxFontManager* fontMgrArg, GFxLog* logArg) :
pFontManager(fontMgrArg), pHighlight(NULL), pLog(logArg)
{
    pDocument = *new DocumentText(this, allocatorVar);
    FormatCounter = 1;
    BeginSelection = EndSelection = GFC_MAX_UPINT;
    SetAlignment(Align_Left);
    SetVAlignment(VAlign_None);
    SetTextAutoSize(TAS_None);
    Flags = RTFlags = 0;
    ViewRect.Clear();
    pImageSubstitutor = NULL;
    SetFontScaleFactor(1);
    MaxLength = 0;

    SetAutoFit();
    SetDefaultShadow();
    TextWidth = TextHeight = 0;
}
