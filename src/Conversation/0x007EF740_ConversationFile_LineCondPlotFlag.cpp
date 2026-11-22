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
    int LineCondPlotFlag(unsigned int line);
};

// FUNCTION: 0x007EF740
int ConversationFile::LineCondPlotFlag(unsigned int line)
{
    Gff4::StructReader lineRd;
    Gff4::StructReader* r = (Gff4::StructReader*)GetLine(&lineRd, line);
    void* fd;
    {
        unsigned int tv1[4];
        fd = ((Gff4::TemplateView*)r->GetTemplateView(tv1))->FindFieldById(0x2fb0);
    }
    Gff4::StructReader cond = r->GetStructField((Gff4::Field*)fd);
    if (cond.dataPtr != 0) {
        line = 0;
        unsigned int tv2[4];
        void* fd2 = ((Gff4::TemplateView*)cond.GetTemplateView(tv2))->FindFieldById(0x300d);
        return cond.ReadDword((unsigned int*)fd2, &line);
    }
    return 0;
}
