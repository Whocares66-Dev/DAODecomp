#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declarations bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView

class Conversation {
};

class ConversationFile : public Conversation {
public:
    bool EndPlotTest();
};

// FUNCTION: 0x007EF210
bool ConversationFile::EndPlotTest()
{
    int local10[4];
    unsigned char local31;
    Gff4::StructReader local20;

    ((Gff4::ImageView*)this)->GetRootStructReader(&local20);
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)local20.GetTemplateView(local10))->FindFieldById(0x2ee3);
    Gff4::StructReader local30 = local20.GetStructField(field);
    if (local30.dataPtr != 0) {
        local31 = 1;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(local10))->FindFieldById(0x300e);
        unsigned char value = local30.ReadByte(field2, &local31);
        return reinterpret_cast<const bool&>(value);
    }
    return true;
}


