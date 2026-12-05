// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"

extern const char *const g_gfxTagLoaderNames[3];

// FUNCTION: 0x009206C0
GFxEditTextCharacterDef::~GFxEditTextCharacterDef()
{
}

// FUNCTION: 0x00923080 GFxEditTextCharacterDef::`scalar deleting destructor'

// FUNCTION: 0x00923DB0
void GSTDCALL GFx_CSMTextSettings(GFxLoadProcess *load, const GFxTagInfo &)
{
    GFxStream *stream = load->GetStream();
    UInt16 id = stream->ReadU16();
    stream = load->GetStream();
    volatile UInt flags = stream->ReadUInt(2);
    UInt grid = stream->ReadUInt(3);
    Float thickness = stream->ReadFloat();
    Float sharpness = stream->ReadFloat();
    if (stream->IsVerboseParse())
    {
        load->LogParse("CSMTextSettings, id = %d\n", id);
        load->LogParse("  FlagType = %s, GridFit = %s\n", const_cast<const UInt &>(flags) == 0 ? "System" : "Internal",
                       g_gfxTagLoaderNames[grid]);
        load->LogParse("  Thinkness = %f, Sharpnesss = %f\n", thickness, sharpness);
    }

    GFxResourceHandle handle;
    if (load->GetResourceHandle(&handle, GFxResourceId(id)))
    {
        GFxResource *resource = handle.GetResourcePtr();
        if (!resource)
            return;
        if ((resource->GetResourceTypeCode() & 0xff00) == 0x8300)
            static_cast<GFxEditTextCharacterDef *>(resource)->SetAAForReadability();
        else if ((resource->GetResourceTypeCode() & 0xff00) == 0x8200)
            static_cast<GFxStaticTextCharacterDef *>(resource)->SetAAForReadability();
    }
}

// FUNCTION: 0x009249B0
GFxEditTextCharacterDef::GFxEditTextCharacterDef()
    : FontId(0), TextHeight(1.0f), MaxLength(0), LeftMargin(0), RightMargin(0), Indent(0), Leading(0)
{
    Flags = 0;
    Alignment = ALIGN_LEFT;
    Color.SetRed(0);
    Color.SetGreen(0);
    Color.SetBlue(0);
    Color.SetAlpha(255);
    static_cast<volatile Float &>(TextRect.Left) = 0;
    static_cast<volatile Float &>(TextRect.Top) = 0;
    Float zero = 0;
    Float end = zero + zero;
    TextRect.Right = end;
    TextRect.Bottom = end;
}

// FUNCTION: 0x00924A40
void GSTDCALL GFx_DefineEditTextLoader(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    UInt16 id = load->ReadU16();
    GFxEditTextCharacterDef *definition = new GFxEditTextCharacterDef;
    load->LogParse("EditTextChar, id = %d\n", id);
    definition->Read(load, tag.TagType);
    load->AddResource(GFxResourceId(id), definition);
    if (definition)
        definition->Release();
}
