#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// StructReader.h also defines partial views. Keep the complete view types above.
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView
class ConversationFile {
public:
    int EndScriptParameter();
};

// FUNCTION: 0x007EF290
int ConversationFile::EndScriptParameter()
{
    Gff4::StructReader root;
    int tvBuf[4];
    unsigned int value;

    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    Gff4::Field* field = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(tvBuf))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(field);
    if (sub.dataPtr != 0) {
        value = 0;
        unsigned int* field2 = static_cast<unsigned int*>(reinterpret_cast<Gff4::TemplateView*>(sub.GetTemplateView(tvBuf))->FindFieldById(0x3010));
        return sub.ReadDword(field2, &value);
    }
    return 0;
}
