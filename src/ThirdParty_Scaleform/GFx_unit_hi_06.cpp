// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxFontManager.h"
#include "gfx/Text/GFxTextDocView.h"

GFxTextAllocator *__fastcall FUN_00956180(GFxMovieRoot *root);
float FUN_00920110(float pixels);

// Computes text field dimensions and font ascent and descent for the supplied
// text format.
// From src/ThirdParty_Scaleform/0x009A20C0_FUN_009A20C0.cpp
// FUNCTION: 0x009A20C0
void GASTextFormatProto::GetTextExtent(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (!fn.NArgs)
        return;
    if (!fn.CheckThisPtr(GASObjectInterface::Object_TextFormat))
    {
        fn.ThisPtrError("TextFormat", 0, 0);
        return;
    }

    GASTextFormatObject *format = static_cast<GASTextFormatObject *>(fn.ThisPtr);
    GFxASCharacter *target = fn.Env->GetTarget();
    if (!target)
        return;
    target->AddRef();

    GASObject *result = new GASObject(fn.Env);
    {
        union {
            double value;
            float widthTwips;
        } widthOrAscent;
        GASString text = fn.Arg(0).ToString(fn.Env);
        GFxTextDocView *doc = new GFxTextDocView(FUN_00956180(fn.Env->GetMovieRoot()), target->GetFontManager(), 0);
        doc->GetStyledText()->SetNewLine0D();
        doc->SetAutoSizeX();
        doc->SetAutoSizeY();

        {
            if (fn.Env->GetVersion() >= 7 && fn.NArgs >= 2)
            {
                widthOrAscent.value = fn.Arg(1).ToNumber(fn.Env);
                doc->ClearAutoSizeX();
                doc->SetWordWrap();
                Float widthPixels = static_cast<Float>(widthOrAscent.value);
                widthOrAscent.widthTwips = FUN_00920110(widthPixels);
                float zero = 0.0f;
                GRectF rect(zero, zero, widthOrAscent.widthTwips + zero, zero + zero);
                doc->SetViewRect(rect);
            }
            doc->SetMultiline();

            GFxTextFormat textFormat;
            GFxTextParagraphFormat paragraphFormat;
            textFormat.InitByDefaultValues();
            paragraphFormat.InitByDefaultValues();
            textFormat = textFormat.Merge(format->TextFormat);
            paragraphFormat = paragraphFormat.Merge(format->ParagraphFormat);
            doc->SetDefaultTextFormat(textFormat);
            doc->SetDefaultParagraphFormat(paragraphFormat);
            doc->SetText(text.ToCStr());
            doc->Format();

            result->SetConstMemberRaw(fn.Env->GetSC(), "textFieldWidth", TwipsToPixels(doc->GetTextWidth() + 80.0));
            result->SetConstMemberRaw(fn.Env->GetSC(), "textFieldHeight", TwipsToPixels(doc->GetTextHeight() + 80.0));
            result->SetConstMemberRaw(fn.Env->GetSC(), "width",
                                      TwipsToPixels(static_cast<double>(doc->GetTextWidth())));
            result->SetConstMemberRaw(fn.Env->GetSC(), "height",
                                      TwipsToPixels(static_cast<double>(doc->GetTextHeight())));

            const bool italic = textFormat.IsItalic();
            const bool bold = textFormat.IsBold();
            const char *fontName = textFormat.GetFontName().ToCStr();
            unsigned flags = (bold ? GFxFont::FF_Bold : 0) | (italic ? GFxFont::FF_Italic : 0) | GFxFont::FF_DeviceFont;
            GFxFontHandle *font = doc->GetFontManager()->CreateFontHandle(fontName, flags, true, 0);
            widthOrAscent.value = 0.0;
            GASNumber descent = 0.0;
            if (font)
            {
                widthOrAscent.value = font->GetFont()->GetAscent();
                descent = font->GetFont()->GetDescent();
            }
            if (widthOrAscent.value == 0.0)
                widthOrAscent.value = 960.0;
            if (descent == 0.0)
                descent = 1024.0 - widthOrAscent.value;

            const double size = PixelsToTwips(static_cast<double>(textFormat.GetFontSize())) * 0.0009765625;
            unsigned descentPixels = static_cast<unsigned>(TwipsToPixels(size * descent));
            unsigned ascentPixels = static_cast<unsigned>(TwipsToPixels(size * widthOrAscent.value));
            result->SetConstMemberRaw(fn.Env->GetSC(), "ascent", static_cast<GASNumber>(ascentPixels));
            result->SetConstMemberRaw(fn.Env->GetSC(), "descent", static_cast<GASNumber>(descentPixels));

            fn.Result->SetAsObject(result);
            if (font)
                font->Release();
        }
        doc->Release();
    }
    if (result)
        result->Release();
    target->Release();
}

#include "gfx/GFxValue.h"

void FUN_009CBE00(const GASFnCall &fn);

// Forwards a GASFnCall to FUN_009CBE00.
// From src/ThirdParty_Scaleform/0x009CBE70_FUN_009CBE70.cpp
// FUNCTION: 0x009CBE70
void FUN_009CBE70(const GASFnCall &fn)
{
    FUN_009CBE00(fn);
}
