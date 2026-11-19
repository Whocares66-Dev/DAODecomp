namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    int pad[3];
    void* GetTemplateView(void* out);
    void* MakeListReader(void* valueRef, void* result);
};
}

class Conversation {
public:
    void* GetLine(void* out, unsigned int index);
};

class ConversationFile : public Conversation {
public:
    unsigned int LineChildCount(unsigned int line);
};

// FUNCTION: 0x007EF5B0
unsigned int ConversationFile::LineChildCount(unsigned int line)
{
    struct { char* a; char* b; } list;
    int local10[4];
    int local20[4];

    Gff4::StructReader* reader = (Gff4::StructReader*)GetLine(local20, line);
    void* fd = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x3070);
    reader->MakeListReader(&list, fd);
    int o = (int)list.b;
    int b = (int)list.a;
    if (b != 0) {
        if (o != -1)
            return *(unsigned int*)(b + o);
    }
    return 0;
}
