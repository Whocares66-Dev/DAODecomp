#ifndef INC_IMEMANAGER_H
#define INC_IMEMANAGER_H

#include "GConfig.h"
#include "GFxLoader.h"
#include "GTypes2DF.h"

#ifndef GFC_NO_IME_SUPPORT
class GFxASCharacter;
class GFxIMEEvent;

class GFxIMECandidateListStyle : public GNewOverrideBase
{
    UInt32 TextColor;
    UInt32 BackgroundColor;
    UInt32 IndexBackgroundColor;
    UInt32 SelectedTextColor;
    UInt32 SelectedBackgroundColor;
    UInt32 SelectedIndexBackgroundColor;
    UInt32 ReadingWindowTextColor;
    UInt32 ReadingWindowBackgroundColor;
    UInt FontSize;
    UInt ReadingWindowFontSize;
    enum
    {
        Flag_TextColor = 0x01,
        Flag_BackgroundColor = 0x02,
        Flag_IndexBackgroundColor = 0x04,
        Flag_SelectedTextColor = 0x08,
        Flag_SelectedBackgroundColor = 0x10,
        Flag_SelectedIndexBackgroundColor = 0x20,
        Flag_FontSize = 0x40,
        Flag_ReadingWindowTextColor = 0x80,
        Flag_ReadingWindowBackgroundColor = 0x100,
        Flag_ReadingWindowFontSize = 0x200
    };
    UInt16 Flags;

  public:
    GFxIMECandidateListStyle() : Flags(0)
    {
    }

    void SetTextColor(UInt32 colorArg)
    {
        Flags |= Flag_TextColor;
        TextColor = colorArg;
    }
    UInt32 GetTextColor() const
    {
        return (HasTextColor()) ? TextColor : 0;
    }
    void ClearTextColor()
    {
        Flags &= (~Flag_TextColor);
    }
    bool HasTextColor() const
    {
        return (Flags & Flag_TextColor) != 0;
    }

    void SetBackgroundColor(UInt32 backgrArg)
    {
        Flags |= Flag_BackgroundColor;
        BackgroundColor = backgrArg;
    }
    UInt32 GetBackgroundColor() const
    {
        return (HasBackgroundColor()) ? BackgroundColor : 0;
    }
    void ClearBackgroundColor()
    {
        Flags &= (~Flag_BackgroundColor);
    }
    bool HasBackgroundColor() const
    {
        return (Flags & Flag_BackgroundColor) != 0;
    }

    void SetIndexBackgroundColor(UInt32 backgrArg)
    {
        Flags |= Flag_IndexBackgroundColor;
        IndexBackgroundColor = backgrArg;
    }
    UInt32 GetIndexBackgroundColor() const
    {
        return (HasIndexBackgroundColor()) ? IndexBackgroundColor : 0;
    }
    void ClearIndexBackgroundColor()
    {
        Flags &= (~Flag_IndexBackgroundColor);
    }
    bool HasIndexBackgroundColor() const
    {
        return (Flags & Flag_IndexBackgroundColor) != 0;
    }

    void SetSelectedTextColor(UInt32 colorArg)
    {
        Flags |= Flag_SelectedTextColor;
        SelectedTextColor = colorArg;
    }
    UInt32 GetSelectedTextColor() const
    {
        return (HasSelectedTextColor()) ? SelectedTextColor : 0;
    }
    void ClearSelectedTextColor()
    {
        Flags &= (~Flag_SelectedTextColor);
    }
    bool HasSelectedTextColor() const
    {
        return (Flags & Flag_SelectedTextColor) != 0;
    }

    void SetSelectedBackgroundColor(UInt32 backgrArg)
    {
        Flags |= Flag_SelectedBackgroundColor;
        SelectedBackgroundColor = backgrArg;
    }
    UInt32 GetSelectedBackgroundColor() const
    {
        return (HasSelectedBackgroundColor()) ? SelectedBackgroundColor : 0;
    }
    void ClearSelectedBackgroundColor()
    {
        Flags &= (~Flag_SelectedBackgroundColor);
    }
    bool HasSelectedBackgroundColor() const
    {
        return (Flags & Flag_SelectedBackgroundColor) != 0;
    }

    void SetSelectedIndexBackgroundColor(UInt32 backgrArg)
    {
        Flags |= Flag_SelectedIndexBackgroundColor;
        SelectedIndexBackgroundColor = backgrArg;
    }
    UInt32 GetSelectedIndexBackgroundColor() const
    {
        return (HasSelectedIndexBackgroundColor()) ? SelectedIndexBackgroundColor : 0;
    }
    void ClearSelectedIndexBackgroundColor()
    {
        Flags &= (~Flag_SelectedIndexBackgroundColor);
    }
    bool HasSelectedIndexBackgroundColor() const
    {
        return (Flags & Flag_SelectedIndexBackgroundColor) != 0;
    }

    void SetFontSize(UInt fsArg)
    {
        Flags |= Flag_FontSize;
        FontSize = fsArg;
    }
    UInt GetFontSize() const
    {
        return (HasFontSize()) ? FontSize : 0;
    }
    void ClearFontSize()
    {
        Flags &= (~Flag_FontSize);
    }
    bool HasFontSize() const
    {
        return (Flags & Flag_FontSize) != 0;
    }

    void SetReadingWindowTextColor(UInt fsArg)
    {
        Flags |= Flag_ReadingWindowTextColor;
        ReadingWindowTextColor = fsArg;
    }
    UInt GetReadingWindowTextColor() const
    {
        return (HasReadingWindowTextColor()) ? ReadingWindowTextColor : 0;
    }
    void ClearReadingWindowTextColor()
    {
        Flags &= (~Flag_ReadingWindowTextColor);
    }
    bool HasReadingWindowTextColor() const
    {
        return (Flags & Flag_ReadingWindowTextColor) != 0;
    }

    void SetReadingWindowBackgroundColor(UInt fsArg)
    {
        Flags |= Flag_ReadingWindowBackgroundColor;
        ReadingWindowBackgroundColor = fsArg;
    }
    UInt GetReadingWindowBackgroundColor() const
    {
        return (HasReadingWindowBackgroundColor()) ? ReadingWindowBackgroundColor : 0;
    }
    void ClearReadingWindowBackgroundColor()
    {
        Flags &= (~Flag_ReadingWindowBackgroundColor);
    }
    bool HasReadingWindowBackgroundColor() const
    {
        return (Flags & Flag_ReadingWindowBackgroundColor) != 0;
    }

    void SetReadingWindowFontSize(UInt fsArg)
    {
        Flags |= Flag_ReadingWindowFontSize;
        ReadingWindowFontSize = fsArg;
    }
    UInt GetReadingWindowFontSize() const
    {
        return (HasReadingWindowFontSize()) ? ReadingWindowFontSize : 0;
    }
    void ClearReadingWindowFontSize()
    {
        Flags &= (~Flag_ReadingWindowFontSize);
    }
    bool HasReadingWindowFontSize() const
    {
        return (Flags & Flag_ReadingWindowFontSize) != 0;
    }
};

class GFxIMEManager : public GFxState
{
    friend class GFxMovieRoot;
    friend bool __fastcall FUN_009AE730(const GFxIMEManager *self);

    class GFxIMEManagerImpl *pImpl;

    GFxASCharacter *HandleFocus(GFxMovieView *pmovie, GFxASCharacter *poldFocusedItem, GFxASCharacter *pnewFocusingItem,
                                GFxASCharacter *ptopMostItem); // 0x009AE890

    void OnMouseDown(GFxMovieView *pmovie, int buttonsState, GFxASCharacter *pitemUnderMousePtr); // 0x009AE9C0
    void OnMouseUp(GFxMovieView *pmovie, int buttonsState, GFxASCharacter *pitemUnderMousePtr);

  public:
    GFxIMEManager();
    ~GFxIMEManager();

    void StartComposition();

    void FinalizeComposition(const wchar_t *pstr, UPInt len = GFC_MAX_UPINT);

    void ClearComposition();

    void ReleaseComposition();

    void SetCompositionText(const wchar_t *pstr, UPInt len = GFC_MAX_UPINT);

    void SetCompositionPosition();

    void SetCursorInComposition(UPInt pos);

    void SetWideCursor(bool = true);

    enum TextHighlightStyle
    {
        THS_CompositionSegment = 0,
        THS_ClauseSegment = 1,
        THS_ConvertedSegment = 2,
        THS_PhraseLengthAdj = 3,
        THS_LowConfSegment = 4
    };

    void HighlightText(UPInt pos, UPInt len, TextHighlightStyle style, bool clause);

    void GetMetrics(GRectF *pviewRect, GRectF *pcursorRect, int cursorOffset = 0);

    bool IsTextFieldFocused() const;

    bool IsTextFieldFocused(GFxASCharacter *ptextfield) const;

    bool IsCandidateListLoaded() const;

    void SetIMEMoviePath(const char *pcandidateSwfPath);

    bool SetCandidateListStyle(const GFxIMECandidateListStyle &st);

    bool GetCandidateListStyle(GFxIMECandidateListStyle *pst) const;

    bool AcquireCandidateList();
    // The IME status window (level 9997) and language bar (level 9998) movies, loaded like the candidate list.
    bool AcquireStatusWindow();                     // 0x009AED90
    bool AcquireLanguageBar();                      // 0x009AF0B0
    bool ShowLanguageBar(const char *plangBarPath); // 0x009AF200
    bool ShowStatusWindow();                        // 0x009AF210

    bool GetCandidateListErrorMsg(GFxString *pdest);

    void DoFinalize(); // 0x009AE860

    bool IsTextfieldNull();

    void EnableIME(bool enable); // 0x009AE7B0

    // ActionScript System.IME virtuals (slots 1..8, +0x04..+0x20): proven by
    // GASImeCtorFunction (0x009CADE0 slot 1, 0x009CAE90 slot 3, 0x009CAF10 slot
    // 4, 0x009CAD40 slot 8, 0x00933190 slot 5) and ~GFxMovieRoot (0x0095B470 calls IsMovieActive at
    // +0x28 = slot 10 and ClearActiveMovie at +0x30 = slot 12).
    virtual bool SetConversionMode(UInt convMode)
    {
        GUNUSED(convMode);
        return false;
    }
    virtual const char *GetConversionMode()
    {
        return 0;
    }
    virtual bool SetEnabled(bool enable)
    {
        GUNUSED(enable);
        return false;
    }
    virtual bool GetEnabled()
    {
        return false;
    }
    // Slot 5 (+0x14): the current input language, by value (0x00933190).
    virtual GFxString GetInputLanguage()
    {
        return GFxString();
    }
    virtual UInt GetUnsupportedIMEEvent()
    {
        return 0;
    }
    virtual bool DoConversion()
    {
        return false;
    }
    virtual bool SetCompositionString(const char *pcompString)
    {
        GUNUSED(pcompString);
        return false;
    }

    virtual void SetActiveMovie(GFxMovieView *);
    virtual bool IsMovieActive(GFxMovieView *) const;
    virtual GFxMovieView *GetActiveMovie() const;

    virtual void ClearActiveMovie();

    virtual bool IsCandidateList(const char *pathArg)
    {
        GUNUSED(pathArg);
        return false;
    }
    // Slots 14 and 15 (+0x38, +0x3C): HandleFocus (0x009AE890) asks them about the clicked item's path right after
    // IsCandidateList (+0x34), for the IME status window and language bar movies.
    virtual bool IsStatusWindow(const char *pathArg)
    {
        GUNUSED(pathArg);
        return false;
    }
    virtual bool IsLangBar(const char *pathArg)
    {
        GUNUSED(pathArg);
        return false;
    }

    virtual UInt HandleIMEEvent(GFxMovieView *pmovie, const GFxIMEEvent &imeEvent);

    virtual void IMECommand(GFxMovieView *movieArg, const char *commandArg, const char *paramArg)
    {
        GUNUSED3(movieArg, commandArg, paramArg);
    }

    virtual void OnFinalize()
    {
    }

    virtual void OnShutdown()
    {
    }

    virtual void OnCandidateListLoaded(const char *pcandidateListPath);

    // Slots 21 and 22 (+0x54, +0x58): the status window and language bar loaders' NotifyOnLoadInit
    // (0x009AEBF0, 0x009AEF10) report the loaded movie's path through them.
    virtual void OnStatusWindowLoaded(const char *pstatusWindowPath)
    {
        GUNUSED(pstatusWindowPath);
    }
    virtual void OnLangBarLoaded(const char *plangBarPath)
    {
        GUNUSED(plangBarPath);
    }

    virtual void OnCandidateListStyleChanged(const GFxIMECandidateListStyle &styleArg)
    {
        GUNUSED(styleArg);
    }

    virtual void OnCandidateListStyleRequest(GFxIMECandidateListStyle *pstyle) const;

    virtual void OnEnableIME(bool enableArg)
    {
        GUNUSED(enableArg);
    }
};

inline void GFxSharedState::SetIMEManager(GFxIMEManager *trArg)
{
    SetState(GFxState::State_IMEManager, trArg);
}

inline GPtr<GFxIMEManager> GFxSharedState::GetIMEManager() const
{
    return *(GFxIMEManager *)GetStateAddRef(GFxState::State_IMEManager);
}

#else
class GFxIMECandidateListStyle : public GNewOverrideBase
{
};

class GFxIMEManager : public GFxState
{
  public:
    GFxIMEManager();
};
#endif

#endif
