#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate companion declarations supplied by the reader headers.
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef StructReader
#define TemplateView StructTemplateView
#define ImageView StructImageView
#define ListReader StructListReader
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ListReader
#undef ImageView
#undef TemplateView

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineActiveValueTag(unsigned int line, unsigned int index);
};

// FUNCTION: 0x007EFF80
int Conversation::GetLineActiveValueTag(unsigned int line, unsigned int index)
{
    unsigned int value = 0;
    int list[4];
    int local40[4];
    int local30[4];
    int local10[4];
    Gff4::StructReader* reader = GetLine(local40, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local30))->FindFieldById(0x30d4);
    reader->ReadList(list, field);
    Gff4::StructReader* elem = (Gff4::StructReader*)&(const Gff4::ListStructReader&)((Gff4::ListReader*)list)->GetStructElement(index);
    void* field2 = ((Gff4::TemplateView*)elem->GetTemplateView(local10))->FindFieldById(0x2f47);
    return elem->ReadDword((unsigned int*)field2, &value);
}

