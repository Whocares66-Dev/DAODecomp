#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
struct GFxStyledText;

struct RefCountOps {
    void (__thiscall *AddRef)(GFxStyledText*);
    void (__fastcall *Release)(GFxStyledText*, int);
};

struct GFxStyledText {
    char pad00[8];
    RefCountOps* ops;
    unsigned FUN_009884B0();
};

struct WideText {
    const wchar_t* data;
    unsigned length;
};

struct GFxTextClipboard {
    char pad00[0x24];
    GFxStyledText* styledText;
};

// These two clipboard accessors share machine code with the named graphics getters.
namespace Graphics {

    struct MaterialArtVector4f { int* GetValuePointer(); };
}

struct EditArgs {
    union {
        struct { unsigned pos; GFxStyledText* text; } insertStyled;
        struct { unsigned pos, end; GFxStyledText* text; } replaceStyled;
        struct { unsigned pos; const wchar_t* text; unsigned length; } insertPlain;
        struct { unsigned pos, end; const wchar_t* text; unsigned length; } replacePlain;
    };
};

struct GFxTextDocView {
    unsigned FUN_00992550(unsigned command, const void* arguments);
};

struct GFxTextEditorKit {
    char pad00[0x10];
    GFxTextDocView* view;
    GFxTextClipboard* clipboard;
    char pad18[0x4c];
    unsigned short flags;

    unsigned PasteFromClipboard(unsigned start, unsigned end, bool richText);
};

extern const wchar_t DAT_00ADEF14;

// Pastes plain or styled clipboard text into the selection and returns the new cursor position.
// FUNCTION: 0x00998AF0
unsigned GFxTextEditorKit::PasteFromClipboard(unsigned start, unsigned end, bool richText)
{
    EditArgs args;
    unsigned result = ~0u;
    GFxTextClipboard* source;
    if (!(flags & 1) && (source = clipboard)) {
        unsigned last = end;
        if (last < start) {
            end = start;
            start = last;
        }

        if (richText && source->styledText) {
            GFxStyledText* text = reinterpret_cast<GFxStyledText*>(
                reinterpret_cast<Graphics::MaterialSemantic*>(source)->GetTechnique());
            if (text) {
                text->ops->AddRef(text);
                if (text->FUN_009884B0() > 0) {
                    flags &= ~0x40;
                    if (start == end) {
                        GFxTextDocView* target = view;
                        args.insertStyled.pos = start;
                        args.insertStyled.text = text;
                        result = target->FUN_00992550(2, &args.insertStyled) + start;
                    } else {
                        GFxTextDocView* target = view;
                        args.replaceStyled.pos = start;
                        args.replaceStyled.end = end;
                        args.replaceStyled.text = text;
                        result = target->FUN_00992550(7, &args.replaceStyled) + start;
                    }
                }
                text->ops->Release(text, 0);
            }
        } else {
            const WideText* value = reinterpret_cast<const WideText*>(
                reinterpret_cast<Graphics::MaterialArtVector4f*>(source)->GetValuePointer());
            if (value->length > 0) {
                flags &= ~0x40;
                if (start == end) {
                    unsigned length = value->length;
                    const wchar_t* data = value->data ? value->data : &DAT_00ADEF14;
                    args.insertPlain.length = length;
                    GFxTextDocView* target = view;
                    args.insertPlain.pos = start;
                    args.insertPlain.text = data;
                    result = target->FUN_00992550(1, &args.insertPlain) + start;
                } else {
                    unsigned length = value->length;
                    const wchar_t* data = value->data ? value->data : &DAT_00ADEF14;

                    args.replacePlain.text = data;
                    args.replacePlain.length = length;
                    GFxTextDocView* target = view;
                    args.replacePlain.pos = start;
                    args.replacePlain.end = end;
                    result = target->FUN_00992550(6, &args.replacePlain) + start;
                }
            }
        }
    }
    return result;
}
