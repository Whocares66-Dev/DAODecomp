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
}

class Conversation {
public:
    void* GetLine(void* out, unsigned int index);
};

class ConversationFile : public Conversation {
public:
    const wchar_t* LineCondPlotGuid(unsigned int line);
};

// FUNCTION: 0x007EF6B0
const wchar_t* ConversationFile::LineCondPlotGuid(unsigned int line)
{
    struct Bufs { unsigned int lineOut[4]; unsigned int tv[4]; };
    Gff4::StructReader sub;
    Bufs b;
    Gff4::StructReader* sr = (Gff4::StructReader*)GetLine(b.lineOut, line);
    void* fd = ((Gff4::TemplateView*)sr->GetTemplateView(b.tv))->FindFieldById(0x2fb0);
    sr->GetStructField(&sub, fd);
    if (sub.dataPtr != 0) {
        wchar_t* def = (wchar_t*)L"";
        void* fd2 = ((Gff4::TemplateView*)sub.GetTemplateView(b.tv))->FindFieldById(0x300c);
        return sub.ReadStringPtr(fd2, &def);
    }
    return L"";
}
