namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById();
};
class StructReader {
public:
    void * GetTemplateView(void* out, unsigned int fieldId);
    int ReadDword(void* field, int* value);
};
}

namespace std {
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    bool VectorContains(unsigned int* value);
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    char pad1[0x60 - 0x24];
    std::vector<unsigned int> usedLines;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool WasLineUsedThisConversation(int line);
};

// FUNCTION: 0x007F05B0
bool Conversation::WasLineUsedThisConversation(int line)
{
    int value = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, line);
    void* view = reader->GetTemplateView(local10, 0x2fae);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    if (reader->ReadDword(field, &value) == 1) {
        return usedLines.VectorContains((unsigned int*)&line);
    }
    return false;
}
