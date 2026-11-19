namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out);
    int ReadDword(void* field, int* out);
    int pad[4];
};
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineIcon(int lineIndex);
};

// FUNCTION: 0x007F0120
int Conversation::GetLineIcon(int lineIndex)
{
    int value = 0;
    int lineBuf[4];
    int viewBuf[4];
    Gff4::StructReader* line = reinterpret_cast<Conversation*>(&dlgData)->GetLine(lineBuf, lineIndex);
    void* field = reinterpret_cast<Gff4::TemplateView*>(line->GetTemplateView(viewBuf))->FindFieldById(0x2fad);
    return line->ReadDword(field, &value);
}
