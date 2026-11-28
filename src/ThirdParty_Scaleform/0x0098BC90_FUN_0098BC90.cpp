#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
class GFxTextParagraphFormat;
struct ParagraphFormatOps
{
    void(__thiscall *AddRef)(GFxTextParagraphFormat *);
    void(__fastcall *Release)(GFxTextParagraphFormat *, int);
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    void Release();
    virtual ~GFxTextParagraphFormat() throw()
    {
        Release();
    }
    GFxTextParagraphFormat *FUN_009A08C0(GFxTextParagraphFormat *, GFxTextParagraphFormat *);
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24;
    char unk28, pad29;
    short unk2A;
};
struct FormatTable
{
    GFxTextParagraphFormat *FUN_0098B850(GFxTextParagraphFormat *);
};
struct FormatOwner
{
    char pad0[12];
    GFxTextParagraphFormat *unkC;
    char pad10[20];
    short unk24;
    void FUN_0098BC90(FormatTable *, GFxTextParagraphFormat *);
};
// Merges and interns a paragraph format, replacing the current reference.
// FUNCTION: 0x0098BC90
void FormatOwner::FUN_0098BC90(FormatTable *table, GFxTextParagraphFormat *format)
{
    GFxTextParagraphFormat *result;
    if (unkC)
    {
        int storage[11];
        result = table->FUN_0098B850(unkC->FUN_009A08C0((GFxTextParagraphFormat *)storage, format));
        ((GFxTextParagraphFormat *)storage)->GFxTextParagraphFormat::~GFxTextParagraphFormat();
    }
    else
        result = table->FUN_0098B850(format);
    if (result)
        result->AddRef();
    if (unkC)
        unkC->GRefCountBaseImpl::Release();
    unkC = result;
    ++*(volatile short *)&unk24;
    if (result)
        result->GRefCountBaseImpl::Release();
}
