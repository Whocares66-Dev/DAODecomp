// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRenderer.h"
#include "gfx/GFxText.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GUTF8Util.h"
#include <new>
#include "gfx/GFxArray.h"
#include "gfx/GASTextFieldCtorFunction.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxShapeWithStyles.h"
#include "gfx/Text/GFxTextDocView.h"

class GASStyleSheetObject;

extern GASNameFunction g_gasTextFieldCharacterFunctionTable[];

extern const GASNameFunction g_gasTextFieldFunctionTable[];

// Allocates storage and initializes the Scaleform reference-count markers.
#include "GRefCountBaseImpl.h"

static __forceinline bool HasStyleSheet(const GFxEditTextCharacter &field)
{
    // The first member of the optional CSS holder is the stylesheet reference.
    return field.pCSS && field.pCSS->pASStyleSheet;
}

static __forceinline void SetTextFieldDirty(GFxEditTextCharacter *field)
{
    GFxMovieRoot *root = field->GetMovieRoot();
    if (root)
        root->SetDirtyFlag();
}

// FUNCTION: 0x00920270 GASObjectInterface::SetConstMemberRaw

// FUNCTION: 0x009202F0 GASObjectInterface::SetConstMemberRaw

// FUNCTION: 0x00920B20
void GASTextFieldProto::setTextFormat(const GASFnCall &fn)
{
    if (!fn.ThisPtr || fn.ThisPtr->GetObjectType() != GASObjectInterface::Object_TextField)
        return;
    GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
    if (!HasStyleSheet(*field))
    {
        if (fn.NArgs == 1)
        {
            GASObject *obj = fn.Arg(0).ToObject(fn.Env);
            if (obj && obj->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *fmt = static_cast<GASTextFormatObject *>(obj);
                field->pDocument->SetTextFormat(fmt->TextFormat);
                field->pDocument->SetParagraphFormat(fmt->ParagraphFormat);
                field->SetDirtyFlag();
            }
        }
        else if (fn.NArgs == 2)
        {
            GASObject *obj = fn.Arg(1).ToObject(fn.Env);
            if (obj && obj->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *fmt = static_cast<GASTextFormatObject *>(obj);
                field->pDocument->SetTextFormat(fmt->TextFormat, (UInt)fn.Arg(0).ToNumber(fn.Env));
                field->pDocument->SetParagraphFormat(fmt->ParagraphFormat, (UInt)fn.Arg(0).ToNumber(fn.Env));
                field->SetDirtyFlag();
            }
        }
        else if (fn.NArgs >= 3)
        {
            GASObject *obj = fn.Arg(2).ToObject(fn.Env);
            if (obj && obj->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *fmt = static_cast<GASTextFormatObject *>(obj);
                UInt first = (UInt)fn.Arg(0).ToNumber(fn.Env);
                UInt last = (UInt)fn.Arg(1).ToNumber(fn.Env);
                if (first <= last)
                {
                    field->pDocument->SetTextFormat(fmt->TextFormat, first, last);
                    field->pDocument->SetParagraphFormat(fmt->ParagraphFormat, first, last);
                    field->SetDirtyFlag();
                }
            }
        }
    }
}

// FUNCTION: 0x00920DA0
void GASTextFieldProto::getNewTextFormat(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        const GFxTextFormat *textFormat = field->pDocument->GetDefaultTextFormat();
        const GFxTextParagraphFormat *paragraphFormat = field->pDocument->GetDefaultParagraphFormat();

        GPtr<GASTextFormatObject> format = *new GASTextFormatObject(fn.Env);
        if (textFormat)
            format->SetTextFormat(fn.Env->GetSC(), *textFormat);
        if (paragraphFormat)
            format->SetParagraphFormat(fn.Env->GetSC(), *paragraphFormat);
        fn.Result->SetAsObject(format);
    }
    else
        fn.Result->SetUndefined();
}

// FUNCTION: 0x00920E70
void GASTextFieldProto::replaceText(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 3)
        {
            GASNumber begin = fn.Arg(0).ToNumber(fn.Env);
            GASNumber end = fn.Arg(1).ToNumber(fn.Env);
            GASString text = fn.Arg(2).ToString(fn.Env);
            UInt length = text.GetLength();
            UPInt first = (UPInt)begin;
            UPInt last = (UPInt)end;
            if (first <= last)
            {
                const GFxTextFormat *textFormat;
                const GFxTextParagraphFormat *paragraphFormat;
                if (first >= field->pDocument->GetLength())
                {
                    textFormat = field->pDocument->GetDefaultTextFormat();
                    paragraphFormat = field->pDocument->GetDefaultParagraphFormat();
                }
                else
                {
                    field->pDocument->GetTextAndParagraphFormat(&textFormat, &paragraphFormat, first);
                }
                wchar_t buffer[1024];
                if (length < sizeof(buffer) / sizeof(buffer[0]))
                {
                    GUTF8Util::DecodeString(buffer, text.ToCStr());
                    field->pDocument->ReplaceText(buffer, first, last);
                }
                else
                {
                    wchar_t *decoded = static_cast<wchar_t *>(GALLOC((length + 1) * sizeof(wchar_t)));
                    GUTF8Util::DecodeString(decoded, text.ToCStr());
                    field->pDocument->ReplaceText(decoded, first, last);
                    GFREE(decoded);
                }
                if (field->pDocument->HasEditorKit())
                    field->pDocument->GetEditorKit()->SetCursorPos(first + length, false);
                if (paragraphFormat)
                    field->pDocument->SetParagraphFormat(*paragraphFormat, first, first + length);
                if (textFormat)
                    field->pDocument->SetTextFormat(*textFormat, first, first + length);
                field->SetDirtyFlag();
            }
        }
    }
}

// FUNCTION: 0x009210B0
void GASTextFieldProto::replaceSel(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1 && field->pDocument->HasEditorKit())
        {
            GASString text = fn.Arg(0).ToString(fn.Env);

            const GFxTextFormat *textFormat = field->pDocument->GetDefaultTextFormat();
            const GFxTextParagraphFormat *paragraphFormat = field->pDocument->GetDefaultParagraphFormat();

            UInt length = text.GetLength();
            UPInt first = field->pDocument->GetEditorKit()->GetBeginSelection();
            UPInt last = field->pDocument->GetEditorKit()->GetEndSelection();
            wchar_t buffer[1024];
            if (length < sizeof(buffer) / sizeof(buffer[0]))
            {
                GUTF8Util::DecodeString(buffer, text.ToCStr());
                field->pDocument->ReplaceText(buffer, first, last);
            }
            else
            {
                wchar_t *bufferPtr = (wchar_t *)GALLOC((length + 1) * sizeof(wchar_t));
                GUTF8Util::DecodeString(bufferPtr, text.ToCStr());
                field->pDocument->ReplaceText(bufferPtr, first, last);
                GFREE(bufferPtr);
            }
            field->pDocument->GetEditorKit()->SetCursorPos(first + length, false);
            if (paragraphFormat)
                field->pDocument->SetParagraphFormat(*paragraphFormat, first, first + length);
            if (textFormat)
                field->pDocument->SetTextFormat(*textFormat, first, first + length);
            field->SetDirtyFlag();
        }
    }
}

// FUNCTION: 0x00921280
void GASTextFieldProto::appendText(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1)
        {
            GASString text = fn.Arg(0).ToString(fn.Env);
            field->pDocument->AppendText(text.ToCStr());
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x00921330
void GASTextFieldProto::appendHtml(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1)
        {
            GASString text = fn.Arg(0).ToString(fn.Env);
            field->pDocument->AppendHtml(text.ToCStr());
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x009213E0
void GASTextFieldProto::getCharIndexAtPoint(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 2)
        {
            GASNumber x = fn.Arg(0).ToNumber(fn.Env);
            GASNumber y = fn.Arg(1).ToNumber(fn.Env);
            UPInt index = field->pDocument->GetCharIndexAtPoint(Float(PixelsToTwips(x)), Float(PixelsToTwips(y)));
            if (!GTL::IsMax(index))
                fn.Result->SetNumber(GASNumber(index));
            else
                fn.Result->SetNumber(-1);
        }
    }
}

// FUNCTION: 0x009214E0
void GASTextFieldProto::getLineIndexAtPoint(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 2)
        {
            GASNumber x = fn.Arg(0).ToNumber(fn.Env);
            GASNumber y = fn.Arg(1).ToNumber(fn.Env);
            UInt index = field->pDocument->GetLineIndexAtPoint(Float(PixelsToTwips(x)), Float(PixelsToTwips(y)));
            if (!GTL::IsMax(index))
                fn.Result->SetNumber(GASNumber(index));
            else
                fn.Result->SetNumber(-1);
        }
    }
}

// FUNCTION: 0x009215E0
void GASTextFieldProto::getLineOffset(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UPInt offset = field->pDocument->GetLineOffset(UInt(index));
                if (!GTL::IsMax(offset))
                    fn.Result->SetNumber(GASNumber(offset));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x009216B0
void GASTextFieldProto::getLineLength(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UPInt length = field->pDocument->GetLineLength(UInt(index));
                if (!GTL::IsMax(length))
                    fn.Result->SetNumber(GASNumber(length));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x00921780
void GASTextFieldProto::getLineMetrics(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            GFxTextDocView::LineMetrics metrics;
            if (index >= 0 && field->pDocument->GetLineMetrics(UInt(index), &metrics))
            {
                void *storage = GRefCountBaseImpl::operator new(sizeof(GASObject));
                GPtr<GASObject> object;
                object.GetRawRef() = storage ? ::new (storage) GASObject(fn.Env) : 0;
                {
                    GASValue metric(GASValue::NUMBER);
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Ascent));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "ascent", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Descent));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "descent", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Width));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "width", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Height));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "height", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.Leading));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "leading", metric);
                    if (metric.T.Type >= GASValue::STRING)
                        metric.DropRefs();

                    metric.T.Type = GASValue::NUMBER;
                    metric.NV.NumberValue = TwipsToPixels(static_cast<GASNumber>(metrics.FirstCharXOff));
                    object->SetConstMemberRaw(fn.Env->GetSC(), "x", metric);
                }
                fn.Result->SetAsObject(object);
            }
            else
                fn.Result->SetUndefined();
        }
    }
}

// FUNCTION: 0x00921A30
void GASTextFieldProto::getLineText(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetUndefined();
            else
            {
                UPInt length = 0;
                const wchar_t *line = field->pDocument->GetLineText(UInt(index), &length);
                if (line)
                {
                    GFxString text;
                    text.AppendString(line, (SPInt)length);
                    GASString string = fn.Env->CreateString(text);
                    fn.Result->SetString(string);
                }
                else
                    fn.Result->SetString(fn.Env->CreateConstString(""));
            }
        }
    }
}

// FUNCTION: 0x00921B50
void GASTextFieldProto::getFirstCharInParagraph(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UPInt offset = field->pDocument->GetFirstCharInParagraph(UInt(index));
                if (!GTL::IsMax(offset))
                    fn.Result->SetNumber(GASNumber(offset));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x00921C20
void GASTextFieldProto::getLineIndexOfChar(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            SInt index = SInt(fn.Arg(0).ToNumber(fn.Env));
            if (index < 0)
                fn.Result->SetNumber(-1);
            else
            {
                UInt offset = field->pDocument->GetLineIndexOfChar(UInt(index));
                if (!GTL::IsMax(offset))
                    fn.Result->SetNumber(GASNumber(offset));
                else
                    fn.Result->SetNumber(-1);
            }
        }
    }
}

// FUNCTION: 0x00921CF0
void GASTextFieldProto::copyToClipboard(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        GFxTextEditorKit *editor = field->pDocument->GetEditorKit();
        if (editor)
        {
            bool richText = editor->DoesUseRichClipboard();
            UInt first = (UInt)editor->GetBeginSelection();
            UInt last = (UInt)editor->GetEndSelection();
            if (fn.NArgs >= 1)
                richText = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                first = (UInt)fn.Arg(1).ToNumber(fn.Env);
            if (fn.NArgs >= 3)
                last = (UInt)fn.Arg(2).ToNumber(fn.Env);
            editor->CopyToClipboard(first, last, richText);
        }
    }
}

// FUNCTION: 0x00921E10
void GASTextFieldProto::cutToClipboard(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (field->pDocument->HasEditorKit())
        {
            GFxTextEditorKit *editor = field->pDocument->GetEditorKit();
            bool richText = editor->DoesUseRichClipboard();
            UInt first = (UInt)editor->GetBeginSelection();
            UInt last = (UInt)editor->GetEndSelection();
            if (fn.NArgs >= 1)
                richText = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                first = (UInt)fn.Arg(1).ToNumber(fn.Env);
            if (fn.NArgs >= 3)
                last = (UInt)fn.Arg(2).ToNumber(fn.Env);
            editor->CutToClipboard(first, last, richText);
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x00921F60
void GASTextFieldProto::pasteFromClipboard(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (field->pDocument->HasEditorKit())
        {
            GFxTextEditorKit *editor = field->pDocument->GetEditorKit();
            bool richText = editor->DoesUseRichClipboard();
            UInt first = (UInt)editor->GetBeginSelection();
            UInt last = (UInt)editor->GetEndSelection();
            if (fn.NArgs >= 1)
                richText = fn.Arg(0).ToBool(fn.Env);
            if (fn.NArgs >= 2)
                first = (UInt)fn.Arg(1).ToNumber(fn.Env);
            if (fn.NArgs >= 3)
                last = (UInt)fn.Arg(2).ToNumber(fn.Env);
            editor->PasteFromClipboard(first, last, richText);
            SetTextFieldDirty(field);
        }
    }
}

// FUNCTION: 0x009223E0
GFxTextHighlightInfo GASTextFieldProto::ParseStyle(const GASFnCall &fn, UInt paramIndex,
                                                   const GFxTextHighlightInfo &initialHInfo)
{
    GFxTextHighlightInfo hinfo = initialHInfo;
    if (fn.NArgs >= 1)
    {
        GPtr<GASObject> pobj = fn.Arg(paramIndex).ToObject(fn.Env);
        if (pobj)
        {
            GASValue val;
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("textColor"), &val))
            {
                if (val.ToString(fn.Env) == "none")
                    hinfo.ClearTextColor();
                else
                {
                    GASNumber c = val.ToNumber(fn.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(c))
                        hinfo.SetTextColor(GColor((UInt32)c | 0xFF000000));
                }
            }
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("backgroundColor"), &val))
            {
                if (val.ToString(fn.Env) == "none")
                    hinfo.ClearBackgroundColor();
                else
                {
                    GASNumber c = val.ToNumber(fn.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(c))
                        hinfo.SetBackgroundColor(GColor((UInt32)c | 0xFF000000));
                }
            }
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("underlineColor"), &val))
            {
                if (val.ToString(fn.Env) == "none")
                    hinfo.ClearUnderlineColor();
                else
                {
                    GASNumber c = val.ToNumber(fn.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(c))
                        hinfo.SetUnderlineColor(GColor((UInt32)c | 0xFF000000));
                }
            }
            if (pobj->GetMember(fn.Env, fn.Env->CreateConstString("underlineStyle"), &val))
            {
                GASString str = val.ToString(fn.Env);
                if (str == "dotted")
                    hinfo.SetDottedUnderline();
                else if (str == "single")
                    hinfo.SetSingleUnderline();
                else if (str == "thick")
                    hinfo.SetThickUnderline();
                else if (str == "ditheredSingle")
                    hinfo.SetDitheredSingleUnderline();
                else if (str == "ditheredThick")
                    hinfo.SetDitheredThickUnderline();
                else
                    hinfo.ClearUnderlineStyle();
            }
        }
    }
    return hinfo;
}

// FUNCTION: 0x00922C50 GFxLogBase<GFxCharacter>::LogScriptWarning

// FUNCTION: 0x009236B0
void GASTextFieldProto::removeTextField(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (field->GetDepth() < 16384)
        {
            field->LogScriptWarning("%s.removeMovieClip() failed - depth must be >= 0\n", field->GetName().ToCStr());
            return;
        }
        field->RemoveDisplayObject();
    }
}

// FUNCTION: 0x00924580 std::garray<GWeakPtr<GASObject> >::resize_impl

// FUNCTION: 0x00924AF0
void GASTextFieldProto::getCharBoundaries(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            UInt index = (UInt)fn.Arg(0).ToNumber(fn.Env);
            __declspec(align(64)) const float origin = 0.0f;
            GRectF characterBounds(GPointF(origin, origin), GSizeF(origin, origin));
            if (field->pDocument->GetCharBoundaries(&characterBounds, index))
            {
                GPtr<GASRectangleObject> rectangle = *new GASRectangleObject(fn.Env);

                GASRect bounds;
                bounds.Left = TwipsToPixels(GASNumber(characterBounds.Left));
                bounds.Top = TwipsToPixels(GASNumber(characterBounds.Top));
                bounds.Right = TwipsToPixels(GASNumber(characterBounds.Right));
                bounds.Bottom = TwipsToPixels(GASNumber(characterBounds.Bottom));

                rectangle->SetProperties(fn.Env, bounds);

                fn.Result->SetAsObject(rectangle.GetPtr());
            }
            else
                fn.Result->SetNull();
        }
    }
}

// FUNCTION: 0x00924C60
void GASTextFieldProto::getExactCharBoundaries(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            UInt index = (UInt)fn.Arg(0).ToNumber(fn.Env);
            __declspec(align(64)) const float origin = 0.0f;
            GRectF characterBounds(GPointF(origin, origin), GSizeF(origin, origin));
            if (field->pDocument->GetExactCharBoundaries(&characterBounds, index))
            {
                GPtr<GASRectangleObject> rectangle = *new GASRectangleObject(fn.Env);

                GASRect bounds;
                bounds.Left = TwipsToPixels(GASNumber(characterBounds.Left));
                bounds.Top = TwipsToPixels(GASNumber(characterBounds.Top));
                bounds.Right = TwipsToPixels(GASNumber(characterBounds.Right));
                bounds.Bottom = TwipsToPixels(GASNumber(characterBounds.Bottom));
                rectangle->SetProperties(fn.Env, bounds);

                fn.Result->SetAsObject(rectangle.GetPtr());
            }
            else
                fn.Result->SetNull();
        }
    }
}

// FUNCTION: 0x00925B50
void GASTextFieldProto::getTextFormat(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        UPInt first = 0, last = GFC_MAX_UPINT;
        if (fn.NArgs >= 1)
        {
            GASNumber value = fn.Arg(0).ToNumber(fn.Env);
            if (value >= 0)
                first = (UInt)value;
        }
        if (fn.NArgs >= 2)
        {
            GASNumber value = fn.Arg(1).ToNumber(fn.Env);
            if (value >= 0)
                last = (UInt)value;
        }
        if (first <= last)
        {
            GFxTextFormat textFormat;
            GFxTextParagraphFormat paragraphFormat;
            field->pDocument->GetTextAndParagraphFormat(&textFormat, &paragraphFormat, first, last);

            GPtr<GASTextFormatObject> format = *new GASTextFormatObject(fn.Env);
            format->SetTextFormat(fn.Env->GetSC(), textFormat);
            format->SetParagraphFormat(fn.Env->GetSC(), paragraphFormat);
            fn.Result->SetAsObject(format);
        }
        else
            fn.Result->SetUndefined();
    }
    else
        fn.Result->SetUndefined();
}

// FUNCTION: 0x00925D20
void GASTextFieldProto::setNewTextFormat(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (!HasStyleSheet(*field) && fn.NArgs >= 1)
        {
            GASObject *object = fn.Arg(0).ToObject(fn.Env);
            if (object && object->GetObjectType() == GASObjectInterface::Object_TextFormat)
            {
                GASTextFormatObject *format = static_cast<GASTextFormatObject *>(object);

                const GFxTextFormat *textFormat = field->pDocument->GetDefaultTextFormat();
                const GFxTextParagraphFormat *paragraphFormat = field->pDocument->GetDefaultParagraphFormat();
                field->pDocument->SetDefaultTextFormat(textFormat->Merge(format->TextFormat));
                field->pDocument->SetDefaultParagraphFormat(paragraphFormat->Merge(format->ParagraphFormat));
            }
        }
    }
}

// From src/ThirdParty_Scaleform/0x00928520_GASTextFieldProto_updateImageSubstitution.cpp
// FUNCTION: 0x00928520
void GASTextFieldProto::updateImageSubstitution(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *pthis = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            GASString idStr = fn.Arg(0).ToString(fn.Env);
            if (pthis->pImageDescAssoc)
            {
                GPtr<GFxTextImageDesc> *pdesc;
                {
                    GFxString key(idStr.ToCStr());
                    pdesc = pthis->pImageDescAssoc->get(key);
                }
                if (pdesc)
                {
                    GFxTextImageDesc *desc = *pdesc;
                    if (fn.NArgs >= 2)
                    {
                        if (fn.Arg(1).IsNull() || fn.Arg(1).IsUndefined())
                        {
                            GFxTextDocView::ImageSubstitutor *pimgSubst = pthis->pDocument->CreateImageSubstitutor();
                            if (pimgSubst)
                            {
                                pimgSubst->RemoveImageDesc(desc);
                                pthis->pDocument->SetCompleteReformatReq();
                                pthis->RemoveIdImageDescAssoc(idStr.ToCStr());
                                pthis->SetDirtyFlag();
                            }
                        }
                        else
                        {
                            GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
                            if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_BitmapData)
                            {
                                GASBitmapData *pbmp = static_cast<GASBitmapData *>(pobj);
                                GFxImageResource *pimgRes = pbmp->GetImage();
                                GPtr<GFxShapeWithStyles> pshape = *new GFxShapeWithStyles(0x1fe2);
                                pshape->SetToImage(pimgRes, true);
                                desc->pImageShape = pshape;
                                pthis->SetDirtyFlag();
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x009287C0 GFxTextDocView::ClearImageSubstitutor

// FUNCTION: 0x009296A0
void GASTextFieldProto::setImageSubstitutions(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_TextField)
    {
        GFxEditTextCharacter *field = static_cast<GFxEditTextCharacter *>(fn.ThisPtr);
        if (fn.NArgs >= 1)
        {
            if (fn.Arg(0).IsNull())
            {
                field->ClearIdImageDescAssoc();
                field->pDocument->ClearImageSubstitutor();
                field->pDocument->SetCompleteReformatReq();
                return;
            }
            GASObject *object = fn.Arg(0).ToObject(fn.Env);
            if (object)
            {
                if (object->GetObjectType() == GASObjectInterface::Object_Array)
                {
                    GASArrayObject *array = static_cast<GASArrayObject *>(object);
                    int count = array->GetSize();
                    for (int i = 0; i < count; ++i)
                        field->ProceedImageSubstitution(fn, i, array->GetElementPtr(i));
                }
                else
                    field->ProceedImageSubstitution(fn, 0, &fn.Arg(0));
            }
            else
            {
                field->LogScriptWarning("%s.setImageSubstitutions() failed: parameter should "
                                        "be either 'null', object or array\n",
                                        field->GetName().ToCStr());
            }
        }
    }
}

// FUNCTION: 0x00929B40
GASObject *GASTextFieldCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASTextFieldObject(penv);
}

// FUNCTION: 0x00929C80
GASTextFieldProto::GASTextFieldProto(GASStringContext *context, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASTextFieldObject>(context, prototype, constructor)
{
    GASAsBroadcaster::InitializeProto(context, this);
    InitFunctionMembers(context, g_gasTextFieldCharacterFunctionTable, prototype);
    SetConstMemberRaw(context, "scroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "hscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "maxscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "maxhscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);

    SetConstMemberRaw(context, "background", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "backgroundColor", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "border", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "borderColor", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "bottomScroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(context, "mouseWheelEnabled", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);

    InitFunctionMembers(context, g_gasTextFieldFunctionTable, NULL);

    SetIMECompositionStringStyles(GFxTextCompositionString::GetDefaultStyles());
}

// FUNCTION: 0x0096D130 GASPrototype<GASTextFieldObject,GASEnvironment>::GetMemberRaw

const GASNameFunction g_gasTextFieldFunctionTable[] = {
    {"appendText", &GASTextFieldProto::appendText},
    {"appendHtml", &GASTextFieldProto::appendHtml},
    {"copyToClipboard", &GASTextFieldProto::copyToClipboard},
    {"cutToClipboard", &GASTextFieldProto::cutToClipboard},
    {"getCharBoundaries", &GASTextFieldProto::getCharBoundaries},
    {"getCharIndexAtPoint", &GASTextFieldProto::getCharIndexAtPoint},
    {"getExactCharBoundaries", &GASTextFieldProto::getExactCharBoundaries},
    {"getFirstCharInParagraph", &GASTextFieldProto::getFirstCharInParagraph},
    {"getIMECompositionStringStyle", &GASTextFieldProto::GetIMECompositionStringStyle},
    {"getLineIndexAtPoint", &GASTextFieldProto::getLineIndexAtPoint},
    {"getLineIndexOfChar", &GASTextFieldProto::getLineIndexOfChar},
    {"getLineOffset", &GASTextFieldProto::getLineOffset},
    {"getLineMetrics", &GASTextFieldProto::getLineMetrics},
    {"getLineText", &GASTextFieldProto::getLineText},
    {"getLineLength", &GASTextFieldProto::getLineLength},
    {"pasteFromClipboard", &GASTextFieldProto::pasteFromClipboard},
    {"setIMECompositionStringStyle", &GASTextFieldProto::SetIMECompositionStringStyle},
    {"setImageSubstitutions", &GASTextFieldProto::setImageSubstitutions},
    {"updateImageSubstitution", &GASTextFieldProto::updateImageSubstitution},
    {0, 0}};

GASNameFunction g_gasTextFieldCharacterFunctionTable[] = {{"getDepth", &GFxASCharacter::CharacterGetDepth},
                                                          {"getTextFormat", &GASTextFieldProto::getTextFormat},
                                                          {"getNewTextFormat", &GASTextFieldProto::getNewTextFormat},
                                                          {"setTextFormat", &GASTextFieldProto::setTextFormat},
                                                          {"setNewTextFormat", &GASTextFieldProto::setNewTextFormat},
                                                          {"replaceSel", &GASTextFieldProto::replaceSel},
                                                          {"replaceText", &GASTextFieldProto::replaceText},
                                                          {"removeTextField", &GASTextFieldProto::removeTextField},
                                                          {0, 0}};

// FUNCTION: 0x0096D2F0 GASPrototype<GASTextFieldObject,GASEnvironment>::DoesImplement
