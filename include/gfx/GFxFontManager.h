#ifndef INC_GFXFONTMANAGER_H
#define INC_GFXFONTMANAGER_H

#include "GUTF8Util.h"
#include "GTLTypes.h"
#include "GFxFontResource.h"
#include "GFxStringHash.h"
class GFxResourceWeakLib;

class GFxFontManager;
class GFxFontManagerStates;
class GFxMovieDefImpl;

class GFxFontHandle : public GNewOverrideBase
{
    friend class GFxFontManager;

    SInt RefCount;

    GFxFontManager *pFontManager;

    UInt OverridenFontFlags;

    GFxString FontName;

  public:
    // At +0x10, before pFont (+0x14) and pSourceMovieDef (+0x18): the exe's
    // construction (0x0099FD60, Alloc(0x1C)) stores 1.0f at +0x10, and the
    // inlined destructor (in 0x00993BF0) releases +0x18, then +0x14, then
    // FontName.
    Float FontScaleFactor;

    GPtr<GFxFontResource> pFont;

    GPtr<GFxMovieDef> pSourceMovieDef;

    GFxFontHandle(GFxFontManager *managerArg, GFxFontResource *fontArg, const char *fontNameArg = 0,
                  UInt overridenFontFlagsArg = 0, GFxMovieDef *defImplArg = 0)
        : RefCount(1), pFontManager(managerArg), OverridenFontFlags(overridenFontFlagsArg), FontScaleFactor(1.f),
          pFont(fontArg), pSourceMovieDef(defImplArg)
    {

        if (fontNameArg && (GFxString::CompareNoCase(fontArg->GetName(), fontNameArg) != 0))
            FontName = fontNameArg;
    }
    GFxFontHandle(const GFxFontHandle &fArg)
        : RefCount(1), pFontManager(fArg.pFontManager), OverridenFontFlags(fArg.OverridenFontFlags),
          FontName(fArg.FontName), FontScaleFactor(fArg.FontScaleFactor), pFont(fArg.pFont),
          pSourceMovieDef(fArg.pSourceMovieDef)
    {
    }
    inline ~GFxFontHandle();

    GFxFontResource *GetFont() const
    {
        return pFont;
    }
    const char *GetFontName() const
    {
        return FontName.IsEmpty() ? GetFont()->GetName() : FontName.ToCStr();
    }
    UInt GetFontFlags() const
    {
        return GetFont()->GetFontFlags() | OverridenFontFlags;
    }
    bool IsFauxBold() const
    {
        return (OverridenFontFlags & GFxFont::FF_Bold) != 0;
    }
    bool IsFauxItalic() const
    {
        return (OverridenFontFlags & GFxFont::FF_Italic) != 0;
    }
    bool IsFauxBoldItalic() const
    {
        return (OverridenFontFlags & GFxFont::FF_BoldItalic) == GFxFont::FF_BoldItalic;
    }
    UInt GetFauxFontStyle() const
    {
        return (OverridenFontFlags & GFxFont::FF_Style_Mask);
    }
    UInt GetFontStyle() const
    {
        return ((GetFont()->GetFontFlags() | GetFauxFontStyle()) & GFxFont::FF_Style_Mask);
    }

    void AddRef()
    {
        RefCount++;
    }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    bool operator==(const GFxFontHandle &fArg) const
    {
        return pFontManager == fArg.pFontManager && pFont == fArg.pFont &&
               OverridenFontFlags == fArg.OverridenFontFlags && FontName == fArg.FontName &&
               FontScaleFactor == fArg.FontScaleFactor && pSourceMovieDef == fArg.pSourceMovieDef;
    }
};

class GFxFontManager : public GRefCountBase<GFxFontManager>
{
    friend class GFxFontHandle;

  protected:
    struct FontKey
    {
        const char *pFontName;
        UInt FontStyle;

        FontKey() : FontStyle(0)
        {
        }
        FontKey(const char *fontNameArg, UInt styleArg) : pFontName(fontNameArg), FontStyle(styleArg)
        {
        }

        static size_t CalcHashCode(const char *nameArg, size_t namelenArg, UInt fontFlagsArg)
        {
            size_t hashVar = GFxString::BernsteinHashFunctionCIS(nameArg, namelenArg);
            return (hashVar ^ (fontFlagsArg & GFxFont::FF_Style_Mask));
        }
    };

    struct NodePtr
    {
        GFxFontHandle *pNode;

        NodePtr()
        {
        }
        NodePtr(GFxFontHandle *nodeArg) : pNode(nodeArg)
        {
        }
        NodePtr(const NodePtr &otherArg) : pNode(otherArg.pNode)
        {
        }

        bool operator==(const NodePtr &otherArg) const
        {
            if (pNode == otherArg.pNode)
                return 1;

            enum
            {
                FontFlagsMask = GFxFont::FF_CreateFont_Mask | GFxFont::FF_DeviceFont | GFxFont::FF_BoldItalic
            };
            UInt ourFlagsVar = pNode->GetFontFlags() & FontFlagsMask;
            UInt otherFlagsVar = otherArg.pNode->GetFontFlags() & FontFlagsMask;
            return ((ourFlagsVar == otherFlagsVar) &&
                    !GFxString::CompareNoCase(pNode->GetFontName(), otherArg.pNode->GetFontName()));
        }

        bool operator==(const FontKey &keyArg) const
        {
            return (GFxFont::MatchFontFlags_Static(pNode->GetFontFlags(), keyArg.FontStyle) &&
                    !GFxString::CompareNoCase(pNode->GetFontName(), keyArg.pFontName));
        }
    };

    struct NodePtrHashOp
    {

        size_t operator()(const NodePtr &otherArg) const
        {
            GFxFontHandle *nodeVar = otherArg.pNode;
            const char *fontNameVar = nodeVar->GetFontName();
            return (size_t)FontKey::CalcHashCode(fontNameVar, gfc_strlen(fontNameVar),
                                                 nodeVar->pFont->GetFontFlags() | nodeVar->GetFontStyle());
        }
        size_t operator()(const GFxFontHandle *nodeArg) const
        {
            GASSERT(nodeArg != 0);
            const char *fontNameVar = nodeArg->GetFontName();
            return (size_t)FontKey::CalcHashCode(fontNameVar, gfc_strlen(fontNameVar),
                                                 nodeArg->pFont->GetFontFlags() | nodeArg->GetFontStyle());
        }
        size_t operator()(const FontKey &dataArg) const
        {
            return (size_t)FontKey::CalcHashCode(dataArg.pFontName, gfc_strlen(dataArg.pFontName), dataArg.FontStyle);
        }
    };

    typedef GTL::ghash_set<NodePtr, NodePtrHashOp> FontSet;

    FontSet CreatedFonts;

    GFxMovieDefImpl *pDefImpl;
    GFxResourceWeakLib *pUnk18; // +0x18, zeroed by the constructor 0x009A0070 (0x009A00B1)

    GFxFontManagerStates *pFontStates;

    GPtr<GFxFontHandle> pEmptyFont;

    GFxFontMap::MapEntry FontMapEntry;
    GPtr<GFxFontHandle> pUnk30; // +0x30, released by the destructor 0x0099FE30, zeroed at 0x009A00A6

    void RemoveFontHandle(GFxFontHandle *phandle); // 0x0099ED30
    void CommonInit();                             // 0x0099FD60

  public:
    struct FontSearchPathInfo
    {
        int Indent;
        GFxString Info;
        FontSearchPathInfo(int indent = 0) : Indent(indent)
        {
        }
    };

  protected:
    GFxFontHandle *FindOrCreateHandle(const char *pfontName, UInt matchFontFlags, GFxFontResource **ppfoundFont,
                                      FontSearchPathInfo *psearchInfo = NULL);

  public:
    // 0x0099E0F0 receives the shared state cache in ECX and the four font states on the stack.
    static UByte __thiscall UpdateFontStates(GFxFontManagerStates *states, GFxFontLib *lib, GFxFontMap *map,
                                             GFxFontProvider *provider, GFxTranslator *translator);
    GFxFontManager(GFxMovieDefImpl *pdefImpl, GFxSharedState *psharedState);
    GFxFontManager(GFxMovieDefImpl *pdefImpl, GFxFontManagerStates *pstates);
    ~GFxFontManager();
    void CleanCache(); // 0x0099ED50

    GFxFontHandle *CreateFontHandle(const char *pfontName, UInt matchFontFlags);
    GFxFontHandle *GetEmptyFont(); // 0x0099E950
    GFxFontHandle *CreateFontHandle(const char *pfontName, UInt matchFontFlags,
                                    FontSearchPathInfo *psearchInfo); // 0x0099FE80
    GFxFontHandle *CreateFontHandle(const char *pfontName, UInt matchFontFlags, bool allowListOfFonts,
                                    FontSearchPathInfo *psearchInfo); // 0x009A00F0
    GFxFontHandle *CreateFontHandle(const char *fontNameArg, bool boldArg, bool italicArg, bool deviceArg,
                                    bool allowListOfFonts,
                                    FontSearchPathInfo *psearchInfo); // 0x00990800

    GFxFontHandle *CreateFontHandle(const char *fontNameArg, bool boldArg, bool italicArg, bool deviceArg = 0)
    {
        UInt matchFontFlagsVar = ((boldArg) ? GFxFont::FF_Bold : 0) | ((italicArg) ? GFxFont::FF_Italic : 0) |
                                 ((deviceArg) ? GFxFont::FF_DeviceFont : 0);
        return CreateFontHandle(fontNameArg, matchFontFlagsVar);
    }

    GFxFontHandle *CreateAnyFontHandle(const char *pfontName);
};

inline GFxFontHandle::~GFxFontHandle()
{

    if (pFontManager)
        pFontManager->RemoveFontHandle(this);
}

typedef char GFxFontManager_size[sizeof(GFxFontManager) == 0x34 ? 1 : -1]; // the allocation (call at
                                                                           // 0x0096CCA2) pushes 0x34
#endif
