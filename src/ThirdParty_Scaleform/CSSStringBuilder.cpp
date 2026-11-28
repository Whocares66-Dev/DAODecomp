#include "CSSStringBuilder.h"

// From src/ThirdParty_Scaleform/0x009AD3E0_FUN_009AD3E0.cpp
// FUNCTION: 0x009AD3E0
void CSSStringBuilder::Visit(TextRef *name, GASValue *value, int unused)
{
    TextRef *original = name;
    const char *s = name->obj->text;

    if (!strcmp(s, "fontFamily"))
    {
        name = (TextRef *)s;
        out->FUN_0090F970("font-family");
    }
    else if (name = (TextRef *)s, !strcmp((const char *)name, "fontSize"))
        out->FUN_0090F970("font-size");
    else if (!strcmp((const char *)name, "fontStyle"))
        out->FUN_0090F970("font-style");
    else if (original->FUN_0091F920("fontWeight"))
        out->FUN_0090F970("font-weight");
    else if (original->FUN_0091F920("letterSpacing"))
        out->FUN_0090F970("letter-spacing");
    else if (original->FUN_0091F920("marginLeft"))
        out->FUN_0090F970("margin-left");
    else if (original->FUN_0091F920("marginRight"))
        out->FUN_0090F970("margin-right");
    else if (original->FUN_0091F920("textAlign"))
        out->FUN_0090F970("text-align");
    else if (original->FUN_0091F920("textDecoration"))
        out->FUN_0090F970("text-decoration");
    else if (original->FUN_0091F920("textIndent"))
        out->FUN_0090F970("text-indent");
    else
        out->FUN_0090F970((const char *)name);
    out->FUN_0090F970(":");
    out->FUN_0090F970(value->FUN_00983980((TextRef *)&name, env, -1)->obj->text);
    RefObj *obj = (RefObj *)name;
    if (--obj->refs == 0)
        obj->FUN_009802B0();
    out->FUN_0090F970(";");
}

void CSSStringBuilder_EmitVtable()
{
    CSSStringBuilder builder;
}
