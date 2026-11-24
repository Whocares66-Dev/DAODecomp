#ifndef INC_GFXLOADER_H
#define INC_GFXLOADER_H

#include "GTypes.h"
#include "GRefCount.h"
#include "GTLTypes.h"
#include "GFxResource.h"

struct GFxMovieInfo;
struct GFxTagInfo;
class GFxSharedState;
class GFxLoader;
class GFxTranslator;
class GFxGradientParams;

struct GFxExporterInfo;
struct GFxImageFileInfo;
class GFxImageCreateInfo;

class GFile;
class GFxMovieDef;
class GFxMovieDataDef;
class GImage;
class GImageInfoBase;
class GRenderer;
class GFxSpecialKeysState;

class GFxRenderConfig;
class GFxRenderStats;
class GFxLog;
class GFxExternalInterface;
class GFxImportVisitor;
class GFxTaskManager;
class GFxFontLib;
class GFxIMEManager;

class GFxState : public GRefCountBase<GFxState>
{
    public:
    enum StateType
    {
        State_None,

        State_RenderConfig,
        State_RenderStats,
        State_Translator,
        State_Log,
        State_ImageLoader,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,

        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,

        State_FontPackParams,
        State_FontCacheManager,
        State_FontLib,
        State_FontProvider,
        State_FontMap,
        State_GradientParams,
        State_TaskManager,
        State_TextClipboard,
        State_TextKeyMap,
        State_PreprocessParams,
        State_IMEManager
    };

    protected:
    StateType SType;
    public:

    GFxState(StateType stArg = State_None) : SType(stArg)
    { SetRefCountMode(GFC_REFCOUNT_THREADSAFE); }
    virtual ~GFxState() { }

    inline StateType GetStateType() const { return SType; }
};

#if 0
class GFxTranslator : public GFxState
{
    public:
    enum TranslateCaps
    {

        Cap_ReceiveHtml = 0x1,

        Cap_ReturnHtml = 0x2,

        Cap_StripTrailingNewLines = 0x4
    };

    GFxTranslator() : GFxState(State_Translator) { }

    virtual UInt GetCaps() const { return 0; }
    inline bool CanReceiveHtml() const { return (GetCaps() & Cap_ReceiveHtml) != 0; }
    inline bool CanReturnHtml() const { return (GetCaps() & Cap_ReturnHtml) != 0; }
    inline bool NeedStripNewLines() const { return (GetCaps() & Cap_StripTrailingNewLines) != 0; }

    virtual bool Translate(GFxWStringBuffer* pbuffer, const wchar_t *pkey) { GUNUSED2(pbuffer, pkey); return false; }
};
#else
class GFxTranslator : public GFxState
{
    public:
    enum TranslateCaps
    {

        Cap_ReceiveHtml = 0x1,

        Cap_ReturnHtml = 0x2,

        Cap_StripTrailingNewLines = 0x4,

        Cap_CustomWordWrapping = 0x8
    };

    enum WordWrappingTypes
    {
        WWT_Default = 0,
        WWT_Hyphenation = 0x1,
        WWT_Asian = 0x2,
        WWT_Prohibition = 0x4,
        WWT_NoHangulWrap = 0x8,
        WWT_Custom = 0x80
    };
    UInt WWMode;

    GFxTranslator() : GFxState(State_Translator), WWMode(WWT_Default) { }
    explicit GFxTranslator(UInt wwModeArg) : GFxState(State_Translator), WWMode(wwModeArg) { }

    virtual UInt GetCaps() const { return 0; }
    inline bool CanReceiveHtml() const { return (GetCaps() & Cap_ReceiveHtml) != 0; }
    inline bool CanReturnHtml() const { return (GetCaps() & Cap_ReturnHtml) != 0; }
    inline bool NeedStripNewLines() const { return (GetCaps() & Cap_StripTrailingNewLines) != 0; }
    inline bool HandlesCustomWordWrapping() const { return (GetCaps() & Cap_CustomWordWrapping) != 0; }

    virtual bool Translate(GFxWStringBuffer* bufferArg, const wchar_t *keyArg) { GUNUSED2(bufferArg, keyArg); return false; }

    struct LineFormatDesc
    {
        const wchar_t* pParaText;
        UPInt ParaTextLen;
        const Float* pWidths;
        UPInt LineStartPos;
        UPInt NumCharsInLine;
        Float VisibleRectWidth;
        Float CurrentLineWidth;
        Float LineWidthBeforeWordWrap;
        Float DashSymbolWidth;

        UPInt ProposedWordWrapPoint;

        bool UseHyphenation;
    };
    virtual bool OnWordWrapping(LineFormatDesc* pdesc);
};
#endif

class GFxImageLoader : public GFxState
{
    public:
    GFxImageLoader() : GFxState(State_ImageLoader) { }

    virtual GImageInfoBase* LoadImage(const char *purl) = 0;
};

class GFxActionControl : public GFxState
{
    protected:
    UInt ActionFlags;

    public:

    enum ActionControlFlags
    {
        Action_Verbose = 0x01,
        Action_ErrorSuppress = 0x02,
        Action_LogRootFilenames = 0x04,
        Action_LogChildFilenames = 0x08,
        Action_LogAllFilenames = 0x04 | 0x08,
        Action_LongFilenames = 0x10,
    };

    GFxActionControl(UInt actionFlagsArg = Action_LogChildFilenames)
    : GFxState(State_ActionControl), ActionFlags(actionFlagsArg)
    { }

    inline void SetActionFlags(UInt actionFlagsArg) { ActionFlags = actionFlagsArg; }
    inline UInt GetActionFlags() const { return ActionFlags; }

    inline void SetVerboseAction(bool verboseActionArg)
    {
        ActionFlags = (ActionFlags & ~(Action_Verbose)) | (verboseActionArg ? Action_Verbose : 0);
    }

    inline void SetActionErrorSuppress(bool suppressErrorsArg)
    {
        ActionFlags = (ActionFlags & ~(Action_ErrorSuppress)) | (suppressErrorsArg ? Action_ErrorSuppress : 0);
    }

    inline void SetLogRootFilenames(bool logRootFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LogRootFilenames)) | (logRootFilenamesArg ? Action_LogRootFilenames : 0);
    }

    inline void SetLogChildFilenames(bool logChildFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LogChildFilenames)) | (logChildFilenamesArg ? Action_LogChildFilenames : 0);
    }

    inline void SetLogAllFilenames(bool logAllFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LogAllFilenames)) | (logAllFilenamesArg ? Action_LogAllFilenames : 0);
    }

    inline void SetLongFilenames(bool longFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LongFilenames)) | (longFilenamesArg ? Action_LongFilenames : 0);
    }

};

class GFxUserEventHandler : public GFxState
{
    public:

    GFxUserEventHandler() : GFxState(State_UserEventHandler) { }

    virtual void HandleEvent(class GFxMovieView* pmovie, const class GFxEvent& event) = 0;
};

class GFxFSCommandHandler : public GFxState
{
    public:
    GFxFSCommandHandler() : GFxState(State_FSCommandHandler) { }

    virtual void Callback(GFxMovieView* pmovie, const char* pcommand, const char* parg) = 0;
};

class GFxFileOpener : public GFxState
{
    public:

    GFxFileOpener();

    virtual GFile* OpenFile(const char *purl);

    virtual SInt64 GetFileModifyTime(const char *purl);

    GFile* OpenFileEx(const char *purl, class GFxLog *plog);
};

class GFxURLBuilder : public GFxState
{
    public:

    GFxURLBuilder() : GFxState(State_URLBuilder) { }

    enum FileUse
    {
        File_Regular,
        File_Import,
        File_ImageImport,
        File_LoadMovie,
        File_LoadVars
    };

    struct LocationInfo
    {
        FileUse Use;
        GFxString FileName;
        GFxString ParentPath;

        LocationInfo(FileUse useArg, const GFxString& filenameArg)
        : Use(useArg), FileName(filenameArg) { }
        LocationInfo(FileUse useArg, const char* filenameArg)
        : Use(useArg), FileName(filenameArg) { }
        LocationInfo(FileUse useArg, const GFxString& filenameArg, const GFxString& athArg)
        : Use(useArg), FileName(filenameArg), ParentPath(athArg) { }
        LocationInfo(FileUse useArg, const char* filenameArg, const char* pathArg)
        : Use(useArg), FileName(filenameArg), ParentPath(pathArg) { }
    };

    virtual void BuildURL(GFxString *ppath, const LocationInfo& loc);

    static bool IsPathAbsolute(const char *putf8str);

    static bool ExtractFilePath(GFxString *ppath);

    private:

    friend class GFxLoadStates;
    static void DefaultBuildURL(GFxString *ppath, const LocationInfo& loc);
};

class GFxImageCreator : public GFxState
{

    bool KeepImageBindData;
    public:

    GFxImageCreator(bool keepImageBindDataArg = 0)
    : GFxState(State_ImageCreator), KeepImageBindData(keepImageBindDataArg)
    { }

    inline bool IsKeepingImageData() const { return KeepImageBindData; }

    virtual GImageInfoBase* CreateImage(const GFxImageCreateInfo &info);

    static GImage* LoadBuiltinImage(GFile* pfile,
    GFxFileConstants::FileFormatType format,
    GFxResource::ResourceUse use);
};

class GFxParseControl : public GFxState
{
    protected:
    UInt ParseFlags;
    public:

    enum VerboseParseConstants
    {
        VerboseParseNone = 0x00,
        VerboseParse = 0x01,
        VerboseParseAction = 0x02,
        VerboseParseShape = 0x10,
        VerboseParseMorphShape = 0x20,
        VerboseParseAllShapes = VerboseParseShape | VerboseParseMorphShape,
        VerboseParseAll = VerboseParse | VerboseParseAction | VerboseParseAllShapes
    };

    GFxParseControl(UInt arseFlagsArg = VerboseParseNone)
    : GFxState(State_ParseControl), ParseFlags(arseFlagsArg)
    { }

    inline void SetParseFlags(UInt arseFlagsArg) { ParseFlags = arseFlagsArg; }
    inline UInt GetParseFlags() const { return ParseFlags; }

    bool IsVerboseParse() const { return (ParseFlags & VerboseParse) != 0; }
    bool IsVerboseParseShape() const { return (ParseFlags & VerboseParseShape) != 0; }
    bool IsVerboseParseMorphShape() const { return (ParseFlags & VerboseParseMorphShape) != 0; }
    bool IsVerboseParseAction() const { return (ParseFlags & VerboseParseAction) != 0; }

};

class GFxProgressHandler : public GFxState
{
    public:
    GFxProgressHandler() : GFxState(State_ProgressHandler) { }

    struct Info
    {
        GFxString FileUrl;
        UInt BytesLoaded;
        UInt TotalBytes;
        UInt FrameLoading;
        UInt TotalFrames;

        Info(const GFxString& fileUrlArg, UInt bytesLoadedArg, UInt totalBytesArg,
        UInt frameLoadingArg, UInt totalFramesArg)
        : FileUrl(fileUrlArg), BytesLoaded(bytesLoadedArg), TotalBytes(totalBytesArg),
        FrameLoading(frameLoadingArg), TotalFrames(totalFramesArg) {}
    };

    virtual void ProgressUpdate(const Info& info) = 0;

    struct TagInfo
    {
        GFxString FileUrl;
        int TagType;
        int TagOffset;
        int TagLength;
        int TagDataOffset;

        TagInfo(const GFxString& fileUrlArg, int tagTypeArg, int tagOffsetArg, int tagLengthArg, int tagDataOffsetArg)
        : FileUrl(fileUrlArg), TagType(tagTypeArg), TagOffset(tagOffsetArg),
        TagLength(tagLengthArg), TagDataOffset(tagDataOffsetArg) {}
    };

    virtual void LoadTagUpdate(const TagInfo& infoArg) { GUNUSED(infoArg); }
};

class GFxGradientParams : public GFxState
{

    UInt RadialGradientImageSize;
    bool AdaptiveGradients;

    public:
    GFxGradientParams()
    : GFxState(State_GradientParams)
    {
        RadialGradientImageSize = 0;
        AdaptiveGradients = true;
    }

    GFxGradientParams(UInt radialSizeArg)
    : GFxState(State_GradientParams)
    {
        RadialGradientImageSize = radialSizeArg;
        AdaptiveGradients = false;
    }

    inline bool IsAdaptive() const { return AdaptiveGradients; }
    inline void SetAdaptive(bool adaptiveArg) { AdaptiveGradients = adaptiveArg; }

    inline UInt GetRadialImageSize() const { return RadialGradientImageSize; }
    inline void SetRadialImageSize(UInt rszArg) { RadialGradientImageSize = rszArg; }
};

class GFxPreprocessParams : public GFxState
{
    Float TessellateScale;
    bool TessellateEdgeAA;

    public:
    GFxPreprocessParams(Float tessScaleArg=1.0f, bool tessEdgeAAArg=true)
    : GFxState(State_PreprocessParams)
    {
        TessellateScale = tessScaleArg;
        TessellateEdgeAA = tessEdgeAAArg;
    }

    inline Float GetTessellateScale() const { return TessellateScale; }
    inline void SetTessellateScale(Float scaleArg) { TessellateScale = scaleArg; }

    inline bool GetTessellateEdgeAA() const { return TessellateEdgeAA; }
    inline void GetTessellateEdgeAA(bool edgeAAArg) { TessellateEdgeAA = edgeAAArg; }
};

class GFxFontResource;

class GFxFontPackParams : public GFxState
{
    public:
    struct TextureConfig
    {

        int NominalSize;

        int PadPixels;

        int TextureWidth, TextureHeight;

        TextureConfig() :
        NominalSize(48),
        PadPixels(3),
        TextureWidth(1024),
        TextureHeight(1024)
        {}
    };

    public:
    GFxFontPackParams() :
    GFxState(State_FontPackParams),
    SeparateTextures(false),
    GlyphCountLimit(0)
    {}

    static const Float GlyphBoundBox;

    void GetTextureConfig(TextureConfig* configArg) { *configArg = PackTextureConfig; }

    void SetTextureConfig(const TextureConfig& config);

    bool GetUseSeparateTextures() const { return SeparateTextures; }
    void SetUseSeparateTextures(bool flagArg) { SeparateTextures = flagArg; }

    int GetGlyphCountLimit() const { return GlyphCountLimit; }
    void SetGlyphCountLimit(int limArg) { GlyphCountLimit = limArg; }

    Float GetDrawGlyphScale(int nominalGlyphHeight);

    static Float GSTDCALL GetTextureGlyphMaxHeight(const GFxFontResource* f);

    virtual StateType GetStateType() const { return State_FontPackParams; }

    private:

    TextureConfig PackTextureConfig;

    bool SeparateTextures;

    int GlyphCountLimit;
};

class GFxFontCacheManager : public GFxState
{
    public:
    struct TextureConfig
    {
        UInt TextureWidth;
        UInt TextureHeight;
        UInt MaxNumTextures;
        UInt MaxSlotHeight;
        UInt SlotPadding;
        UInt TexUpdWidth;
        UInt TexUpdHeight;

        TextureConfig():
        TextureWidth(1024),
        TextureHeight(1024),
        MaxNumTextures(1),
        MaxSlotHeight(48),
        SlotPadding(2),
        TexUpdWidth(256),
        TexUpdHeight(512)
        {}
    };

    GFxFontCacheManager(bool enableDynamicCache=true);
    GFxFontCacheManager(const TextureConfig& config, bool enableDynamicCache=true);
    ~GFxFontCacheManager();

    void InitTextures(GRenderer* ren);

    void GetTextureConfig(TextureConfig* configArg) { *configArg = CacheTextureConfig; }
    void SetTextureConfig(const TextureConfig& config);

    void EnableDynamicCache(bool vArg=true) { DynamicCacheEnabled = vArg; }
    bool IsDynamicCacheEnabled() const { return DynamicCacheEnabled; }

    void SetMaxRasterScale(Float sArg) { MaxRasterScale = sArg; }
    Float GetMaxRasterScale() const { return MaxRasterScale; }

    void SetSteadyCount(UInt nArg) { SteadyCount = nArg; }
    UInt GetSteadyCount() const { return SteadyCount; }

    void SetMaxVectorCacheSize(UInt n);
    UInt GetMaxVectorCacheSize() const { return MaxVectorCacheSize; }

    void SetFauxItalicAngle(Float a);
    Float GetFauxItalicAngle() const { return FauxItalicAngle; }

    void SetFauxBoldRatio(Float r);
    Float GetFauxBoldRatio() const { return FauxBoldRatio; }

    class GFxFontCacheManagerImpl* GetImplementation() { return pCache; }

    private:
    TextureConfig CacheTextureConfig;
    bool DynamicCacheEnabled;
    Float MaxRasterScale;
    UInt SteadyCount;
    UInt MaxVectorCacheSize;
    Float FauxItalicAngle;
    Float FauxBoldRatio;
    class GFxFontCacheManagerImpl* pCache;
};

class GFxFont;
class GFxFontProvider : public GFxState
{
    public:
    GFxFontProvider() : GFxState(State_FontProvider) {}
    virtual ~GFxFontProvider() {}

    virtual GFxFont* CreateFont(const char* name, UInt fontFlags) = 0;

};

class GFxFontMap : public GFxState
{
    class GFxFontMapImpl *pImpl;
    public:
    GFxFontMap();
    virtual ~GFxFontMap();

    enum MapFontFlags
    {

        MFF_Original = 0x0004,

        MFF_Normal = 0x0000,
        MFF_Italic = 0x0001,
        MFF_Bold = 0x0002,
        MFF_BoldItalic = MFF_Italic | MFF_Bold,
    };

    class MapEntry
    {
        public:
        GFxString Name;
        Float ScaleFactor;
        MapFontFlags Flags;

        MapEntry():ScaleFactor(1.f) { Flags = MFF_Original; }
        MapEntry(const GFxString& nameArg, MapFontFlags flagsArg, Float scaleFactorArg = 1.0f) :
        Name(nameArg), ScaleFactor(scaleFactorArg), Flags(flagsArg) { }
        MapEntry(const MapEntry &srcArg) : Name(srcArg.Name), ScaleFactor(srcArg.ScaleFactor), Flags(srcArg.Flags) { }
        MapEntry& operator = (const MapEntry &srcArg)
        { Name = srcArg.Name; ScaleFactor = srcArg.ScaleFactor; Flags = srcArg.Flags; return *this; }

        UInt UpdateFontFlags(UInt originalFlagsArg)
        {
            return (Flags == MFF_Original) ? originalFlagsArg :
            ((originalFlagsArg & ~MFF_BoldItalic) | Flags);
        }
    };

    bool MapFont(const char* pfontName, const char* pnewFontName,
    MapFontFlags mff = MFF_Original, Float scaleFactor = 1.0f);

    bool MapFont(const wchar_t* pfontName, const wchar_t* pnewFontName,
    MapFontFlags mff = MFF_Original, Float scaleFactor = 1.0f);

    bool GetFontMapping(MapEntry* pentry, const char *pfontName);
};

class GFxTextClipboard : public GFxState
{
    protected:
    GFxWStringBuffer PlainText;
    class GFxStyledText* pStyledText;
    protected:
    void SetPlainText(const wchar_t* ptext, UPInt len);
    void SetStyledText(class GFxStyledText*);
    void ReleaseStyledText();
    public:
    GFxTextClipboard();
    virtual ~GFxTextClipboard();

    void SetText(const GFxString&);
    void SetText(const wchar_t* ptext, UPInt len = GFC_MAX_UPINT);
    const GFxWStringBuffer& GetText() const;

    void SetTextAndStyledText(const wchar_t* ptext, UPInt len, class GFxStyledText*);
    class GFxStyledText* GetStyledText() const;

    bool ContainsRichText() const { return pStyledText != NULL; }

    virtual void OnTextStore(const wchar_t* textArg, UPInt lenArg) { GUNUSED2(textArg, lenArg); }
};

class GFxTextKeyMap : public GFxState
{
    public:
    enum KeyAction
    {
        KeyAct_None,
        KeyAct_ToggleSelectionMode,
        KeyAct_EnterSelectionMode,
        KeyAct_LeaveSelectionMode,
        KeyAct_Left,
        KeyAct_Right,
        KeyAct_Up,
        KeyAct_Down,
        KeyAct_PageUp,
        KeyAct_PageDown,
        KeyAct_LineHome,
        KeyAct_LineEnd,
        KeyAct_PageHome,
        KeyAct_PageEnd,
        KeyAct_DocHome,
        KeyAct_DocEnd,
        KeyAct_Backspace,
        KeyAct_Delete,
        KeyAct_Return,
        KeyAct_Copy,
        KeyAct_Paste,
        KeyAct_Cut,
        KeyAct_SelectAll
    };
    enum KeyState
    {
        State_Down,
        State_Up
    };
    struct KeyMapEntry
    {
        KeyAction Action;
        UInt KeyCode;
        UInt SpecKeysPressed;
        KeyState State;

        KeyMapEntry():KeyCode(GFC_MAX_UINT) {}
        KeyMapEntry(KeyAction kaArg, UInt kcArg, UInt8 specKeysArg = 0, KeyState ksArg = State_Down):
        Action(kaArg), KeyCode(kcArg), SpecKeysPressed(specKeysArg), State(ksArg) {}
    };
    GTL::garray<KeyMapEntry> Map;

    GFxTextKeyMap();

    GFxTextKeyMap* InitWindowsKeyMap();
    GFxTextKeyMap* InitMacKeyMap();

    void AddKeyEntry(const KeyMapEntry&);

    const KeyMapEntry* FindFirstEntry(UInt keyCode) const;
    const KeyMapEntry* FindNextEntry(const KeyMapEntry*) const;

    const KeyMapEntry* Find(UInt keyCode, const GFxSpecialKeysState& specKeys, KeyState state) const;
};

class GFxSharedState : public GFxFileConstants
{
    protected:
    virtual GFxSharedState* GetSharedImpl() const { return 0; }

    public:
    virtual ~GFxSharedState () { }

    virtual void SetState(GFxState::StateType stateArg, GFxState* statePtrArg)
    {
        GFxSharedState* pVar = GetSharedImpl();
        GASSERT((statePtrArg == 0) ? 1 : (statePtrArg->GetStateType() == stateArg));
        if (pVar) pVar->SetState(stateArg, statePtrArg);
    }

    virtual GFxState* GetStateAddRef(GFxState::StateType stateArg) const
    {
        GFxSharedState* pVar = GetSharedImpl();
        return pVar ? pVar->GetStateAddRef(stateArg) : 0;
    }

    virtual void GetStatesAddRef(GFxState** stateListArg,
    const GFxState::StateType *statesArg, UInt countArg) const
    {
        GFxSharedState* pVar = GetSharedImpl();
        if (pVar) pVar->GetStatesAddRef(stateListArg, statesArg, countArg);
    }

    inline void SetRenderConfig(GFxRenderConfig* pri);
    inline GPtr<GFxRenderConfig> GetRenderConfig() const;

    inline void SetRenderConfig(GRenderer *prenderer, Float maxError = 1.0f, UInt rendererFlags = 0);
    inline GPtr<GRenderer> GetRenderer() const;

    inline void SetRenderStats(GFxRenderStats* prs);
    inline GPtr<GFxRenderStats> GetRenderStats() const;

    inline void SetLog(GFxLog *plog);
    inline GPtr<GFxLog> GetLog() const;

    inline void SetTranslator(GFxTranslator *trArg) { SetState(GFxState::State_Translator, trArg); }
    inline GPtr<GFxTranslator> GetTranslator() const { return *(GFxTranslator*)GetStateAddRef(GFxState::State_Translator); }

    inline void SetImageLoader(GFxImageLoader* milArg) { SetState(GFxState::State_ImageLoader, milArg); }
    inline GPtr<GFxImageLoader> GetImageLoader() const { return *(GFxImageLoader*)GetStateAddRef(GFxState::State_ImageLoader); }

    inline GImageInfoBase* LoadMovieImage(const char *urlArg)
    { GFxImageLoader* pVar = GetImageLoader(); return pVar ? pVar->LoadImage(urlArg) : 0; }

    inline void SetActionControl(GFxActionControl* acArg) { SetState(GFxState::State_ActionControl, acArg); }
    inline GPtr<GFxActionControl> GetActionControl() const { return *(GFxActionControl*)GetStateAddRef(GFxState::State_ActionControl); }

    inline void SetUserEventHandler(GFxUserEventHandler* riArg) { SetState(GFxState::State_UserEventHandler, riArg); }
    inline GPtr<GFxUserEventHandler> GetUserEventHandler() const { return *(GFxUserEventHandler*)GetStateAddRef(GFxState::State_UserEventHandler); }

    inline void SetFSCommandHandler(GFxFSCommandHandler* psArg){ SetState(GFxState::State_FSCommandHandler, psArg); }
    inline GPtr<GFxFSCommandHandler> GetFSCommandHandler() const { return *(GFxFSCommandHandler*)GetStateAddRef(GFxState::State_FSCommandHandler); }

    inline void SetExternalInterface(GFxExternalInterface* p);
    inline GPtr<GFxExternalInterface> GetExternalInterface() const;

    inline void SetFileOpener(GFxFileOpener *trArg) { SetState(GFxState::State_FileOpener, trArg); }
    inline GPtr<GFxFileOpener> GetFileOpener() const { return *(GFxFileOpener*)GetStateAddRef(GFxState::State_FileOpener); }

    GFile* OpenFileEx(const char *pfilename, class GFxLog *plog);

    GFile* OpenFile(const char *pfilename);

    inline void SetURLBuilder(GFxURLBuilder *trArg) { SetState(GFxState::State_URLBuilder, trArg); }
    inline GPtr<GFxURLBuilder> GetURLBuilder() const { return *(GFxURLBuilder*)GetStateAddRef(GFxState::State_URLBuilder); }

    inline void SetImageCreator(GFxImageCreator *trArg) { SetState(GFxState::State_ImageCreator, trArg); }
    inline GPtr<GFxImageCreator> GetImageCreator() const { return *(GFxImageCreator*)GetStateAddRef(GFxState::State_ImageCreator); }

    GImageInfoBase* CreateImageInfo(const GFxImageCreateInfo& info);

    inline void SetParseControl(GFxParseControl *trArg) { SetState(GFxState::State_ParseControl, trArg); }
    inline GPtr<GFxParseControl> GetParseControl() const { return *(GFxParseControl*)GetStateAddRef(GFxState::State_ParseControl); }

    inline void SetProgressHandler(GFxProgressHandler *trArg) { SetState(GFxState::State_ProgressHandler, trArg); }
    inline GPtr<GFxProgressHandler> GetProgressHandler() const { return *(GFxProgressHandler*)GetStateAddRef(GFxState::State_ProgressHandler); }

    inline void SetImportVisitor(GFxImportVisitor *ptr);
    inline GPtr<GFxImportVisitor> GetImportVisitor() const;

    inline void SetFontPackParams(GFxFontPackParams *trArg) { SetState(GFxState::State_FontPackParams, trArg); }
    inline GPtr<GFxFontPackParams> GetFontPackParams() const { return *(GFxFontPackParams*) GetStateAddRef(GFxState::State_FontPackParams); }

    inline void SetFontCacheManager(GFxFontCacheManager *trArg) { SetState(GFxState::State_FontCacheManager, trArg); }
    inline GPtr<GFxFontCacheManager> GetFontCacheManager() const { return *(GFxFontCacheManager*) GetStateAddRef(GFxState::State_FontCacheManager); }

    inline void SetFontLib(GFxFontLib* pfl);
    inline GPtr<GFxFontLib> GetFontLib() const;

    inline void SetFontProvider(GFxFontProvider *trArg) { SetState(GFxState::State_FontProvider, trArg); }
    inline GPtr<GFxFontProvider> GetFontProvider() const { return *(GFxFontProvider*) GetStateAddRef(GFxState::State_FontProvider); }

    inline void SetFontMap(GFxFontMap *trArg) { SetState(GFxState::State_FontMap, trArg); }
    inline GPtr<GFxFontMap> GetFontMap() const { return *(GFxFontMap*) GetStateAddRef(GFxState::State_FontMap); }

    inline void SetGradientParams(GFxGradientParams *trArg) { SetState(GFxState::State_GradientParams, trArg); }
    inline GPtr<GFxGradientParams> GetGradientParams() const { return *(GFxGradientParams*) GetStateAddRef(GFxState::State_GradientParams); }

    inline void SetPreprocessParams(GFxPreprocessParams *trArg) { SetState(GFxState::State_PreprocessParams, trArg); }
    inline GPtr<GFxPreprocessParams> GetPreprocessParams() const { return *(GFxPreprocessParams*) GetStateAddRef(GFxState::State_PreprocessParams); }

    inline void SetTaskManager(GFxTaskManager *ptr);
    inline GPtr<GFxTaskManager> GetTaskManager() const;

    inline void SetTextClipboard(GFxTextClipboard *trArg) { SetState(GFxState::State_TextClipboard, trArg); }
    inline GPtr<GFxTextClipboard> GetTextClipboard() const { return *(GFxTextClipboard*) GetStateAddRef(GFxState::State_TextClipboard); }

    inline void SetTextKeyMap(GFxTextKeyMap *trArg) { SetState(GFxState::State_TextKeyMap, trArg); }
    inline GPtr<GFxTextKeyMap> GetTextKeyMap() const { return *(GFxTextKeyMap*) GetStateAddRef(GFxState::State_TextKeyMap); }

    inline void SetIMEManager(GFxIMEManager *ptr);
    inline GPtr<GFxIMEManager> GetIMEManager() const;
};

struct GFxMovieInfo
{

    enum SWFFlagConstants
    {
        SWF_Compressed = 0x0001,
        SWF_Stripped = 0x0010,
    };

    UInt Version;
    UInt Flags;
    SInt Width, Height;
    Float FPS;
    UInt FrameCount;
    UInt TagCount;

    UInt16 ExporterVersion;
    UInt32 ExporterFlags;

    void Clear()
    {
        Version = 0;
        Flags = 0;
        Width = Height = 0;
        FrameCount = TagCount = 0;
        FPS = 0.0f;
        ExporterVersion = 0;
        ExporterFlags = 0;
    }

    bool IsStripped() const { return (Flags & SWF_Stripped) != 0; }
    bool IsCompressed() const { return (Flags & SWF_Compressed) != 0; }
};

class GFxWWHelper
{
    public:
    enum BreakInfoFlags
    {
        CBI_NonStartingChar = 1,
        CBI_NonTerminatingChar = 2
    };
    struct CharBreakInfo
    {
        wchar_t Char;
        UByte Flags;
    };
    static CharBreakInfo CharBreakInfoArray[];

    static bool FindCharWithFlags(UInt wwMode, wchar_t c, UInt charBreakFlags);
    static bool IsAsianChar(UInt wwModeArg, wchar_t cArg)
    {
        if (wwModeArg & GFxTranslator::WWT_NoHangulWrap)
        {
            if ((cArg >= 0x1100) && (cArg <= 0x11FF) ||
            (cArg >= 0x3130) && (cArg <= 0x318F) ||
            (cArg >= 0xAC00) && (cArg <= 0xD7A3))
            return false;
        }

        return
        ((cArg >= 0x1100) && (cArg <= 0x11FF) ||
        (cArg >= 0x3000) && (cArg <= 0xD7AF) ||
        (cArg >= 0xF900) && (cArg <= 0xFAFF) ||
        (cArg >= 0xFF00) && (cArg <= 0xFFDC));
    }
    static bool IsNonStartingChar(UInt wwModeArg, wchar_t cArg)
    {
        return FindCharWithFlags(wwModeArg, cArg, CBI_NonStartingChar);
    }
    static bool IsNonTerminatingChar(UInt wwModeArg, wchar_t cArg)
    {
        return FindCharWithFlags(wwModeArg, cArg, CBI_NonTerminatingChar);
    }
    static bool IsWhiteSpaceChar(wchar_t cArg)
    {
        return cArg == L'\t' || cArg == L'\r' || cArg == L' ' || cArg == 0x3000;
    }
    static bool IsLineFeedChar(wchar_t cArg)
    {
        return cArg == L'\n';
    }
    static bool IsLineBreakOpportunityAt(UInt wwModeArg, const wchar_t* wstrArg, UPInt indexArg)
    {
        if (indexArg == 0)
        return false;

        return
        ((IsWhiteSpaceChar(wstrArg[indexArg]) || IsAsianChar(wwModeArg, wstrArg[indexArg]) ||
        IsAsianChar(wwModeArg, wstrArg[indexArg-1] ) || wstrArg[indexArg-1] == L'-')) &&
        !IsNonStartingChar(wwModeArg, wstrArg[indexArg]) && !IsNonTerminatingChar(wwModeArg, wstrArg[indexArg-1]);
    }
    static UPInt FindNextNonWhiteSpace(const wchar_t* wstrArg, UPInt osArg, UPInt maxPosArg)
    {
        while (IsWhiteSpaceChar(wstrArg[osArg]))
        ++osArg;
        if (wstrArg && IsLineFeedChar(wstrArg[osArg]))
        ++osArg;

        return (osArg <= maxPosArg) ? osArg : GFC_MAX_UPINT;
    }
    static UPInt FindPrevNonWhiteSpace(const wchar_t* wstrArg, UPInt osArg)
    {
        SPInt pVar = (SPInt)osArg;
        while (pVar >= 0 && (IsWhiteSpaceChar(wstrArg[pVar]) || IsLineFeedChar(wstrArg[pVar])))
        --pVar;
        return (pVar < 0) ? GFC_MAX_UPINT : (UPInt)pVar;
    }
    static bool IsVowel(wchar_t cArg)
    {
        cArg = gfc_towlower(cArg);
        if (cArg == 'a' || cArg == 'e' || cArg == 'o' || cArg == 'u' || cArg == 'i')
        return true;
        return false;
    }
};

struct GFxExporterInfo
{
    GFxFileConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    UInt16 Version;

    enum ExportFlagConstants
    {
        EXF_GlyphTexturesExported = 0x01,
        EXF_GradientTexturesExported = 0x02,
        EXF_GlyphsStripped = 0x10,
    };
    UInt ExportFlags;
};

class GFxLoader : public GFxSharedState
{

    class GFxLoaderImpl* pImpl;
    GFxResourceLib* pStrongResourceLib;

    protected:
    virtual GFxSharedState* GetSharedImpl() const;

    virtual bool CheckTagLoader(int tagType) const;

    public:

    GFxLoader(GFxFileOpener* pfileOpener = 0,
    UByte verboseParseFlags = GFxParseControl::VerboseParseNone);

    GFxLoader(const GFxLoader& src);

    GEXPORT virtual ~GFxLoader();

    void SetResourceLib(GFxResourceLib *plib);
    GFxResourceLib* GetResourceLib() const;

    enum LoadConstants
    {

        LoadAll = 0x00000000,

        LoadWaitCompletion = 0x00000001,
        LoadWaitFrame1 = 0x00000002,

        LoadOrdered = 0x00000010,

        LoadThreadedBinding = 0x00000020,

        LoadOnThread = 0x00000040,

        LoadKeepBindData = 0x00000080,

        LoadImageFiles = 0x00010000,

        LoadDisableSWF = 0x00080000,

        LoadDisableImports = 0x00100000,

        LoadQuietOpen = 0x00200000,

    };

    bool GetMovieInfo(const char *pfilename, GFxMovieInfo *pinfo, bool getTagCount = 0,
    UInt loadLibConstants = LoadAll );

    GFxMovieDef* CreateMovie(const char *pfilename, UInt loadConstants = LoadAll );

    void UnpinAll();

    void CancelLoading();
};

#ifdef GFC_BUILD_DEBUG
extern "C" int GFx_Compile_without_GFC_BUILD_DEBUG;
#else
extern "C" int GFx_Compile_with_GFC_BUILD_DEBUG;
#endif

GINLINE GFxFileOpener::GFxFileOpener() : GFxState(State_FileOpener)
{
#ifdef GFC_BUILD_DEBUG
    GFx_Compile_without_GFC_BUILD_DEBUG = 0;
#else
    GFx_Compile_with_GFC_BUILD_DEBUG = 0;
#endif
}

#endif
