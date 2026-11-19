// Candidate for 0x007EF190 ConversationFile::EndPlotFlag.

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    int unk00;
    int unk04;
    int unk08;
    void* dataPtr;
    void* GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    int ReadDword(void* field, unsigned int* out);
};
class ImageView {
public:
    void* GetRootStructReader(void* out);
};
}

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
    Gff4::StructReader sub;
    void* fd = ((Gff4::TemplateView*)root.GetTemplateView(tv))->FindFieldById(0x2ee3);
    root.GetStructField(&sub, fd);
    if (sub.dataPtr != 0) {
        unsigned int val = 0;
        void* fd2 = ((Gff4::TemplateView*)sub.GetTemplateView(tv))->FindFieldById(0x300d);
        return sub.ReadDword(fd2, &val);
    }
    return 0;
}
