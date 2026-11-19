namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    int pad0;
    int pad1;
    int pad2;
    void * dataPtr;
    void * GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    int ReadDword(void* field, unsigned int* defaultValue);
};
}

class Conversation {
public:
    char pad0[0x20];
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineActionScriptParameter(unsigned int line);
};

// FUNCTION: 0x007EFBA0
int Conversation::GetLineActionScriptParameter(unsigned int line)
{
    Gff4::StructReader local30;
    int locals[8];
    Gff4::StructReader* reader = GetLine(&locals[0], line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&locals[4]))->FindFieldById(0x2fb1);
    reader->GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        line = 0;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(&locals[4]))->FindFieldById(0x3010);
        return local30.ReadDword(field2, &line);
    }
    return 0;
}
