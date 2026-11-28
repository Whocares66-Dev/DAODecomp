#include "CSSTextFormatLoader.h"

// From src/ThirdParty_Scaleform/0x009AD710_FUN_009AD710.cpp
// FUNCTION: 0x009AD710
void CSSTextFormatLoader::Visit(TextRef *key, GASValue *value, int unused)
{
    RefObj *ref;
    value->FUN_00983980(&ref, env, -1);
    const char *text = ref->text;
    char *end = 0;
    unsigned len = ref->len;
    char *name = *key->text;
    if (!strcmp(name, "color"))
    {
        format->text.SetColor(strtol(text + 1, &end, 16));
    }
    else if (!strcmp(name, "display"))
    {
    }
    else if (!strcmp(name, "fontFamily"))
        format->text.FUN_009A0C20(text, len);
    else if (key->FUN_0091F920("fontSize"))
        format->text.FUN_00985A80((float)strtod(text, &end));
    else if (key->FUN_0091F920("fontStyle"))
    {
        if (!strncmp("normal", text, len < 4 ? len : 4))
            format->text.FUN_009A0E80(0);
        else if (!strncmp("italic", text, len < 9 ? len : 9))
            format->text.FUN_009A0E80(1);
    }
    else if (key->FUN_0091F920("fontWeight"))
    {
        if (!strncmp("normal", text, len < 6 ? len : 6))
            format->text.FUN_009A0E20(0);
        else if (!strncmp("bold", text, len < 4 ? len : 4))
            format->text.FUN_009A0E20(1);
    }
    else if (key->FUN_0091F920("kerning"))
    {
        if (!strncmp("true", text, len < 4 ? len : 4))
            format->text.FUN_009A02A0(0);
        else if (!strncmp("false", text, len < 5 ? len : 5))
            format->text.FUN_009A02A0(1);
    }
    else if (key->FUN_0091F920("letterSpacing"))
        format->text.FUN_00985A50((float)strtod(text, &end));
    else if (key->FUN_0091F920("marginLeft"))
    {
        format->para.SetLeft((float)strtod(text, &end));
    }
    else if (key->FUN_0091F920("marginRight"))
    {
        format->para.SetRight((float)strtod(text, &end));
    }
    else if (key->FUN_0091F920("textAlign"))
    {
        if (!strncmp("left", text, len < 4 ? len : 4))
        {
            format->para.SetAlign(0);
        }
        else if (!strncmp("center", text, len < 6 ? len : 6))
        {
            format->para.SetAlign(3);
        }
        else if (!strncmp("right", text, len < 5 ? len : 5))
        {
            format->para.SetAlign(1);
        }
        else if (!strncmp("justify", text, len < 7 ? len : 7))
        {
            format->para.SetAlign(2);
        }
    }
    else if (key->FUN_0091F920("textDecoration"))
    {
        if (!strncmp("none", text, len < 4 ? len : 4))
            format->text.FUN_009A0280(0);
        else if (!strncmp("underline", text, len < 9 ? len : 9))
            format->text.FUN_009A0280(1);
    }
    else if (key->FUN_0091F920("textIndent"))
    {
        format->para.SetIndent((float)strtod(text, &end));
    }
    RefObj *release = ref;
    if (--release->refs == 0)
        release->FUN_009802B0();
}

CSSTextFormatLoader *CreateCSSTextFormatLoader()
{
    return new CSSTextFormatLoader;
}
