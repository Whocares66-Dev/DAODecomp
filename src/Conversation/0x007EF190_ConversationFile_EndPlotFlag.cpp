// Candidate for 0x007EF190 ConversationFile::EndPlotFlag.

// StructReader.h embeds a partial ImageView with no root-reader declaration.
#include "Gff4/ImageView.h"
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"
#undef ImageView

class ConversationFile {
public:
    int EndPlotFlag();
};

// FUNCTION: 0x007EF190
int ConversationFile::EndPlotFlag()
{
    Gff4::StructReader root;
    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    unsigned int tv[4];
    Gff4::Field* fd = root.GetTemplateView(tv)->FindFieldById(0x2ee3);
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0) {
        unsigned int val = 0;
        unsigned int* fd2 = (unsigned int*)sub.GetTemplateView(tv)->FindFieldById(0x300d);
        return sub.ReadDword(fd2, &val);
    }
    return 0;
}
