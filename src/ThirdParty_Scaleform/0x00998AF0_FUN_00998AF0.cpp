#include "GRefCountImpl.h"
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#include "GFxTextEditorKit.h"  // verified class header (tools/adopt.py)
// These independently consolidated headers have private helper types with shared names.
namespace ClipboardHeader {
#include "GFxTextClipboard.h"  // verified class header (tools/adopt.py)
}
namespace StyledHeader {
#include "GFxStyledText.h"  // verified class header (tools/adopt.py)
}
namespace VectorHeader {
namespace Graphics { using ::Graphics::IMemoryFootprint; }
#include "Graphics/MaterialArtVector4f.h"  // verified class header (tools/adopt.py)
}
namespace DocHeader {
#include "GFxTextDocView.h"  // verified class header (tools/adopt.py)
}
using ClipboardHeader::GFxTextClipboard;
using StyledHeader::GFxStyledText;

struct WideText {
    const wchar_t* data;
    unsigned length;
};
struct EditArgs {
    union {
        struct { unsigned pos; GFxStyledText* text; } insertStyled;
        struct { unsigned pos, end; GFxStyledText* text; } replaceStyled;
        struct { unsigned pos; const wchar_t* text; unsigned length; } insertPlain;
        struct { unsigned pos, end; const wchar_t* text; unsigned length; } replacePlain;
    };
};
// Additional operations absent from the consolidated declarations; no added state.
struct DocCommands : DocHeader::GFxTextDocView {
    unsigned FUN_00992550(unsigned command, const void* arguments);
};
struct EditorCommands : GFxTextEditorKit {
    unsigned PasteFromClipboard(unsigned start, unsigned end, bool richText);
};

extern const wchar_t DAT_00ADEF14;

// Pastes plain or styled clipboard text into the selection and returns the new cursor position.
// FUNCTION: 0x00998AF0
unsigned EditorCommands::PasteFromClipboard(unsigned start, unsigned end, bool richText)
{
    EditArgs args;
    unsigned result = ~0u;
    GFxTextClipboard* source;
    if (!(unk64 & 1) && (source = reinterpret_cast<GFxTextClipboard*>(unk14.p))) {
        unsigned last = end;
        if (last < start) {
            end = start;
            start = last;
        }

        if (richText && source->unk24) {
            GFxStyledText* text = reinterpret_cast<GFxStyledText*>(
                reinterpret_cast<Graphics::MaterialSemantic*>(source)->GetTechnique());
            if (text) {
                reinterpret_cast<StyledHeader::Ref*>(text)->unk8->AddRef(text);
                if (static_cast<unsigned>(reinterpret_cast<ScaleformUnknown*>(text)->FUN_009884B0()) > 0) {
                    unk64 &= ~0x40;
                    if (start == end) {
                        DocCommands* target = reinterpret_cast<DocCommands*>(unk10.p);
                        args.insertStyled.pos = start;
                        args.insertStyled.text = text;
                        result = target->FUN_00992550(2, &args.insertStyled) + start;
                    } else {
                        DocCommands* target = reinterpret_cast<DocCommands*>(unk10.p);
                        args.replaceStyled.pos = start;
                        args.replaceStyled.end = end;
                        args.replaceStyled.text = text;
                        result = target->FUN_00992550(7, &args.replaceStyled) + start;
                    }
                }
                reinterpret_cast<StyledHeader::Ref*>(text)->unk8->Release(text, 0);
            }
        } else {
            const WideText* value = reinterpret_cast<const WideText*>(
                reinterpret_cast<VectorHeader::Graphics::MaterialArtVector4f*>(source)->VectorHeader::Graphics::MaterialArtVector4f::GetValuePointer());
            if (value->length > 0) {
                unk64 &= ~0x40;
                if (start == end) {
                    unsigned length = value->length;
                    const wchar_t* data = value->data ? value->data : &DAT_00ADEF14;
                    args.insertPlain.length = length;
                    DocCommands* target = reinterpret_cast<DocCommands*>(unk10.p);
                    args.insertPlain.pos = start;
                    args.insertPlain.text = data;
                    result = target->FUN_00992550(1, &args.insertPlain) + start;
                } else {
                    unsigned length = value->length;
                    const wchar_t* data = value->data ? value->data : &DAT_00ADEF14;

                    args.replacePlain.text = data;
                    args.replacePlain.length = length;
                    DocCommands* target = reinterpret_cast<DocCommands*>(unk10.p);
                    args.replacePlain.pos = start;
                    args.replacePlain.end = end;
                    result = target->FUN_00992550(6, &args.replacePlain) + start;
                }
            }
        }
    }
    return result;
}
