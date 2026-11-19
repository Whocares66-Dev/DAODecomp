namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void * GetTemplateView(void* out);
    int ReadDword(void* field, unsigned int* out);
};
}

namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
    int pad[4];
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void MarkLineUsedThisConversation(int line);
    char pad1[0x60 - 0x24];
    std::vector<unsigned int> usedLines;
};

// FUNCTION: 0x007F1640
void Conversation::MarkLineUsedThisConversation(int line)
{
    unsigned int local24 = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2fae);
    int r = reader->ReadDword(field, &local24);
    if (r == 1) {
        usedLines.push_back(reinterpret_cast<const unsigned int&>(line));
    }
}
