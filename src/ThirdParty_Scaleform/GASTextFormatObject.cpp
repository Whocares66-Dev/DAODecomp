// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxArray.h"

// FUNCTION: 0x009A14F0
bool GASTextFormatObject::SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                                    const GASPropFlags &flags)
{
    bool set = false;
    if (name == "align")
    {
        GASString str = val.ToString(penv);
        if (str == "left")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
            set = true;
        }
        else if (str == "right")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
            set = true;
        }
        else if (str == "center")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
            set = true;
        }
        else if (str == "justify")
        {
            ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Justify);
            set = true;
        }
    }
    else
    {
        if (name == "blockIndent")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < 0)
                num = 0;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetBlockIndent((UInt)num);
        }
        else if (name == "bold")
        {
            TextFormat.SetBold(val.ToBool(penv));
        }
        else if (name == "bullet")
        {
            ParagraphFormat.SetBullet(val.ToBool(penv));
        }
        else if (name == "color")
        {
            GASNumber num = val.ToNumber(penv);
            if (num >= 0)
                TextFormat.SetColor32((UInt32)num);
        }
        else if (name == "font")
        {
            TextFormat.SetFontList(val.ToString(penv).ToCStr());
        }
        else if (name == "indent")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < -720)
                num = -720;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetIndent((SInt)num);
        }
        else if (name == "italic")
        {
            TextFormat.SetItalic(val.ToBool(penv));
        }
        else if (name == "leading")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < -720)
                num = -720;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetLeading((SInt)num);
        }
        else if (name == "leftMargin")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < 0)
                num = 0;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetLeftMargin((UInt)num);
        }
        else if (name == "rightMargin")
        {
            GASNumber num = val.ToNumber(penv);
            if (num < 0)
                num = 0;
            else if (num > 720)
                num = 720;
            ParagraphFormat.SetRightMargin((UInt)num);
        }
        else if (name == "size")
        {
            GASNumber num = val.ToNumber(penv);
            if (num >= 0)
            {
                if (num < 128)
                    TextFormat.SetFontSize((Float)(UInt)num);
                else
                    TextFormat.SetFontSize(127.0f);
            }
        }
        else if (name == "tabStops")
        {
            if (val.IsObject() && val.ToObject(penv)->GetObjectType() == Object_Array)
            {
                GASArrayObject *parr = static_cast<GASArrayObject *>(val.ToObject(penv));
                ParagraphFormat.SetTabStopsNum(parr->GetSize());
                for (int i = 0, n = parr->GetSize(); i < n; ++i)
                {
                    UInt ts = (UInt)parr->GetElementPtr(i)->ToNumber(penv);
                    parr->SetElement(i, GASValue((GASNumber)ts));
                    ParagraphFormat.SetTabStopsElement(i, ts);
                }
                return GASObject::SetMember(penv, name, GASValue(parr), flags);
            }
        }
        else if (name == "underline")
        {
            TextFormat.SetUnderline(val.ToBool(penv));
        }
        else if (name == "url")
        {
            TextFormat.SetUrl(val.ToString(penv).ToCStr());
        }
        else if (name == "target")
        {
        }
        else
        {
            if (penv->GetVersion() >= 8)
            {
                if (name == "letterSpacing")
                {
                    GASNumber num = val.ToNumber(penv);
                    if (num < -720)
                        num = -720;
                    else if (num > 720)
                        num = 720;
                    TextFormat.SetLetterSpacing((Float)num);
                }
                else if (name == "kerning")
                {
                    TextFormat.SetKerning(val.ToBool(penv));
                }
            }
            if (penv->CheckExtensions())
            {
                if (name == "alpha")
                {
                    GASNumber num = val.ToNumber(penv);
                    if (num < 0)
                        num = 0;
                    else if (num > 100)
                        num = 100;
                    TextFormat.SetAlpha((UInt8)(num * 255.0 / 100.0));
                }
            }
        }
        set = true;
    }
    if (set)
        return GASObject::SetMember(penv, name, val, flags);
    return false;
}

// Emits GASTextFormatObject::GetObjectType (returns Object_TextFormat = 0x1E,
// GASObjectInterface slot 2).
GASPrototype<GASTextFormatObject> *Emit_GASTextFormatObject(GASStringContext *psc, GASObject *pprototype)
{
    return new GASPrototype<GASTextFormatObject>(psc, pprototype);
}

// FUNCTION: 0x009A2C30 GASTextFormatObject::GetObjectType
