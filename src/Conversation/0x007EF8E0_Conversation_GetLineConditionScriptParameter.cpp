namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    int ReadDword(void* field, unsigned int* out);
    int pad[3];
    void* dataPtr;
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
    int GetLineConditionScriptParameter(unsigned int line);
};

// FUNCTION: 0x007EF8E0
int Conversation::GetLineConditionScriptParameter(unsigned int line)
{
    Gff4::StructReader local30;
    Gff4::StructReader local20;
    Gff4::StructReader* reader = GetLine(&local20, line);
    void* field;
    {
        Gff4::StructReader local10;
        field = ((Gff4::TemplateView*)reader->GetTemplateView(&local10))->FindFieldById(0x2fb0);
    }
    reader->GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        line = 0;
        Gff4::StructReader local10b;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(&local10b))->FindFieldById(0x3010);
        return local30.ReadDword(field2, &line);
    }
    return 0;
}
