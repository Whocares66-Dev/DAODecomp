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
    wchar_t* ReadStringPtr(void* field, wchar_t** defaultValue);
};
class ImageView {
public:
    void* GetRootStructReader(void* out);
};
}

class ConversationFile {
public:
    const wchar_t* EndPlotGuid();
};

// FUNCTION: 0x007EEF90
const wchar_t* ConversationFile::EndPlotGuid()
{
    Gff4::StructReader root;
    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    unsigned int tv[4];
    Gff4::StructReader sub;
    void* fd = ((Gff4::TemplateView*)root.GetTemplateView(tv))->FindFieldById(0x2ee3);
    root.GetStructField(&sub, fd);
    if (sub.dataPtr != 0) {
        wchar_t* def = (wchar_t*)L"";
        void* fd2 = ((Gff4::TemplateView*)sub.GetTemplateView(tv))->FindFieldById(0x300c);
        return sub.ReadStringPtr(fd2, &def);
    }
    return L"";
}
