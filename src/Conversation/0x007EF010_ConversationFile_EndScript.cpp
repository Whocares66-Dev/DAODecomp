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
    void* ReadStringPtr(void* field, void* defaultValue);
};
class ImageView {
public:
    void* GetRootStructReader(void* out);
};
}

class Conversation {
};

class ConversationFile : public Conversation {
public:
    const wchar_t* EndScript();
};

// FUNCTION: 0x007EF010
const wchar_t* ConversationFile::EndScript()
{
    int local10[4];
    Gff4::StructReader local20;
    Gff4::StructReader local30;
    unsigned int local34;

    ((Gff4::ImageView*)this)->GetRootStructReader(&local20);
    void* field = ((Gff4::TemplateView*)local20.GetTemplateView(local10))->FindFieldById(0x2ee3);
    local20.GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        local34 = 0;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(local10))->FindFieldById(0x300f);
        return (const wchar_t*)local30.ReadStringPtr(field2, &local34);
    }
    return L"";
}
