#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineActionScript(unsigned int line);
};

struct ConvTemps {
    int a[4];
    int b[4];
};

// FUNCTION: 0x007EFB10
void * Conversation::GetLineActionScript(unsigned int line)
{
    ConvTemps t;
    Gff4::StructReader* reader = GetLine(t.a, line);
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)reader->GetTemplateView(t.b))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        void* defaultValue = &DAT_00adef14;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(t.b))->FindFieldById(0x300f);
        return local30.ReadStringPtr(field2, &defaultValue);
    }
    return &DAT_00adef14;
}
