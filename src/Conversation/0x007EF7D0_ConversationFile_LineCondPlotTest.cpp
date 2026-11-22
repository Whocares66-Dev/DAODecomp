#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

class Conversation {
public:
    void* GetLine(void* out, unsigned int index);
};

class ConversationFile : public Conversation {
public:
    unsigned char LineCondPlotTest(unsigned int line);
};

struct LineCondFrame {
    Gff4::StructReader local20;
    int local10[4];
};

// FUNCTION: 0x007EF7D0
unsigned char ConversationFile::LineCondPlotTest(unsigned int line)
{
    LineCondFrame f;
    Gff4::StructReader* sr = (Gff4::StructReader*)GetLine(&f.local20, line);
    Gff4::Field* fd = (Gff4::Field*)((Gff4::TemplateView*)sr->GetTemplateView(f.local10))->FindFieldById(0x2fb0);
    Gff4::StructReader local30 = sr->GetStructField(fd);
    if (local30.dataPtr != 0) {
        *(unsigned char*)&line = 1;
        void* fd2 = ((Gff4::TemplateView*)local30.GetTemplateView(f.local10))->FindFieldById(0x300e);
        return local30.ReadByte(fd2, (unsigned char*)&line);
    }
    return true;
}
