#ifndef INC_GFXTEXTFORMAT_H
#define INC_GFXTEXTFORMAT_H

#include "GFxAction.h"
#include "Text/GFxStyledText.h"
#include "GFxObjectProto.h"

class GASTextFormatObject;
class GASTextFormatProto;
class GASTextFormatCtorFunction;

class GASTextFormatObject : public GASObject
{
  public:
    GFxTextFormat TextFormat;
    GFxTextParagraphFormat ParagraphFormat;

    GASTextFormatObject(GASStringContext *scArg = 0)
    {
        GUNUSED(scArg);
    }
    GASTextFormatObject(GASStringContext *psc, GASObject *pprototype); // 0x009A2B70
    GASTextFormatObject(GASEnvironment *penv);                         // 0x009A2CC0

    ObjectType GetObjectType() const
    {
        return Object_TextFormat;
    }

    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags()); // 0x009A14F0

    void SetTextFormat(GASStringContext *psc, const GFxTextFormat &textFmt);
    void SetParagraphFormat(GASStringContext *psc, const GFxTextParagraphFormat &paraFmt);
};

class GASTextFormatProto : public GASPrototype<GASTextFormatObject>
{
  public:
    GASTextFormatProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor); // 0x009A3F00

    static const GASNameFunction FunctionTable[]; // 0x00B4FC20

    static void GetTextExtent(const GASFnCall &fn);
};

class GASTextFormatCtorFunction : public GASCFunctionObject
{
  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009A3FA0
    GASTextFormatCtorFunction(GASStringContext *psc);

    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009A3F70

    static void GlobalCtor(const GASFnCall &fn);
};

#endif
