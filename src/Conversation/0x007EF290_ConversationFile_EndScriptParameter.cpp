namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    int unk0;
    int unk4;
    int unk8;
    void* dataPtr;
    void* GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    int ReadDword(void* field, unsigned int* out);
};
class ImageView {
public:
    void GetRootStructReader(void* out);
};
}

class ConversationFile {
public:
    int EndScriptParameter();
};

// FUNCTION: 0x007EF290
int ConversationFile::EndScriptParameter()
{
    Gff4::StructReader root;
    Gff4::StructReader sub;
    int tvBuf[4];
    unsigned int value;

    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    void* field = ((Gff4::TemplateView*)root.GetTemplateView(tvBuf))->FindFieldById(0x2ee3);
    root.GetStructField(&sub, field);
    if (sub.dataPtr != 0) {
        value = 0;
        void* field2 = ((Gff4::TemplateView*)sub.GetTemplateView(tvBuf))->FindFieldById(0x3010);
        return sub.ReadDword(field2, &value);
    }
    return 0;
}
