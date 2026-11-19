namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    int pad[3];
    void* dataPtr;
    void* GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    bool ReadByte(void* field, unsigned char* defaultValue);
};
}

class Conversation {
public:
    void* GetLine(void* out, unsigned int index);
};

class ConversationFile : public Conversation {
public:
    bool LineCondPlotTest(unsigned int line);
};

struct LineCondFrame {
    Gff4::StructReader local30;
    Gff4::StructReader local20;
    int local10[4];
};

// FUNCTION: 0x007EF7D0
bool ConversationFile::LineCondPlotTest(unsigned int line)
{
    LineCondFrame f;

    Gff4::StructReader* sr = (Gff4::StructReader*)GetLine(&f.local20, line);
    void* fd = ((Gff4::TemplateView*)sr->GetTemplateView(f.local10))->FindFieldById(0x2fb0);
    sr->GetStructField(&f.local30, fd);
    if (f.local30.dataPtr != 0) {
        *(unsigned char*)&line = 1;
        void* fd2 = ((Gff4::TemplateView*)f.local30.GetTemplateView(f.local10))->FindFieldById(0x300e);
        return f.local30.ReadByte(fd2, (unsigned char*)&line);
    }
    return true;
}
