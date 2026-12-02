#ifndef INC_GASSTYLESHEETPROTO_H
#define INC_GASSTYLESHEETPROTO_H

// GASStyleSheetObject and GASStyleSheetProto (ActionScript's
// TextField.StyleSheet).
//
// GASStyleSheetObject: RTTI base GASObject, vftable 0x00B50A4C (6 slots) and
// GASObjectInterface's at +0x10 (0x00B509EC). Size 0x34: the prototype object
// is 0x50 = this + the prototype members (two 0xC weak function refs at +0x34
// and +0x40, pInterfaces at +0x4C), the same arithmetic as GASColorObject 0x38
// -> GASColorProto 0x54 (allocs 0x009BA796, 0x009BAC02). Its +0x30 word is
// zeroed by the prototype constructor 0x009AE260 before anything else touches
// it.
//
// GASStyleSheetProto: RTTI base
// GASPrototype<GASStyleSheetObject,GASEnvironment> (vftable 0x00B50A68, +0x10
// 0x00B50A84), own vftable 0x00B50B44 (6 slots, +0x10 0x00B50AE4). Size 0x50:
// alloc at 0x009AE5E3, constructor 0x009AE500 (it runs 0x009AE260, stores both
// vftables, then installs the native table at 0x00B508E0 through 0x009AC430).

#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "Text/GFxStyleSheet.h"

class GASTextFormatObject;

// A struct in the exe (RTTI .?AUCSSTextFormatLoader@@).
struct CSSTextFormatLoader : public GASObjectInterface::MemberVisitor
{
    GASEnvironment *pEnv;
    GASTextFormatObject *pTextFormatObj;

    CSSTextFormatLoader(GASEnvironment *penv, GASTextFormatObject *ptf) : pEnv(penv), pTextFormatObj(ptf)
    {
    }

    virtual void Visit(const GASString &name, const GASValue &val,
                       UByte flags); // 0x009AD710
};

// Prints an object's members as CSS declarations (vftable 0x00B509D4; a struct in
// the exe, RTTI .?AUCSSStringBuilder@@).
struct CSSStringBuilder : public GASObjectInterface::MemberVisitor
{
    GASEnvironment *pEnv;
    GFxString *pDest;

    CSSStringBuilder(GASEnvironment *penv, GFxString *pdest) : pEnv(penv), pDest(pdest)
    {
    }

    virtual void Visit(const GASString &name, const GASValue &val, UByte flags); // 0x009AD3E0
};

class GASStyleSheetObject : public GASObject
{
  public:
    GASStyleSheetObject(GASEnvironment *penv); // 0x009AE150
    GASStyleSheetObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }
    // The destructor is implicit: 0x009AE0F0 (no vftable reset), scalar deleting destructor 0x009AE4E0.
    virtual ObjectType GetObjectType() const; // 0x009AE0D0 (the library calls it GetKind), returns 0x1F

    const GFxTextStyleManager *GetTextStyleManager() const
    {
        return &CSS;
    }
    GFxTextStyleManager *GetTextStyleManager()
    {
        return &CSS;
    }

    void NotifyOnLoad(GASEnvironment *penv, bool success); // 0x009ADF20

  protected:
    GFxTextStyleManager CSS; // +0x30
};

class GFxFileOpener;

// StyleSheet.load(): reads the file on the loading thread (Load), then parses it
// into the style sheet on the movie's thread (Init).
class GFxASCSSFileLoader : public GRefCountBase<GFxASCSSFileLoader>
{
  public:
    GFxASCSSFileLoader()
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }
    virtual ~GFxASCSSFileLoader()
    {
    }
    virtual void Load(const char *filename, GFxFileOpener *pfo) = 0;
    virtual void Init(GASEnvironment *penv, GASObject *ptarget) = 0;
};

// The loader StyleSheet.load() creates (vftable: scalar deleting destructor
// 0x009ADD10, Load 0x009AC640, Init 0x009ADFE0).
class GFxCSSFileLoaderAndParserImpl : public GFxASCSSFileLoader
{
    enum FileTypeEncoding
    {
        UTF8,
        UTF16
    };
    FileTypeEncoding Encoding;
    UByte *pData;
    SInt FileSize;

  public:
    GFxCSSFileLoaderAndParserImpl();          // 0x009AC5E0
    virtual ~GFxCSSFileLoaderAndParserImpl(); // 0x009AC610

    virtual void Load(const char *filename, GFxFileOpener *pfo); // 0x009AC640
    virtual void Init(GASEnvironment *penv, GASObject *ptarget);  // 0x009ADFE0
};

class GASStyleSheetProto : public GASPrototype<GASStyleSheetObject, GASEnvironment>
{
  public:
    GASStyleSheetProto(GASStringContext *psc, GASObject *pprototype,
                       const GASFunctionRef &constructor); // 0x009AE500

    static void GlobalCtor(const GASFnCall &fn); // 0x009AE1D0

    // Natives from the table at 0x00B508E0 (ActionScript names in the library):
    static void clear(const GASFnCall &fn);         // 0x009AC310
    static void parseCSS(const GASFnCall &fn);      // 0x009AC350
    static void getStyle(const GASFnCall &fn);      // 0x009AC6A0
    static void load(const GASFnCall &fn);          // 0x009AD2E0
    static void setStyle(const GASFnCall &fn);      // 0x009AD560
    static void transform(const GASFnCall &fn);     // 0x009ADC30
    static void getStyleNames(const GASFnCall &fn); // 0x009ADD70
};

#endif
