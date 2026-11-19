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
class ImageView {
public:
    void* GetRootStructReader(void* out);
};
}

class Conversation {
};

class ConversationFile : public Conversation {
public:
    bool EndPlotTest();
};

// FUNCTION: 0x007EF210
bool ConversationFile::EndPlotTest()
{
    int local10[4];
    unsigned char local31;
    Gff4::StructReader local30;
    Gff4::StructReader local20;

    ((Gff4::ImageView*)this)->GetRootStructReader(&local20);
    void* field = ((Gff4::TemplateView*)local20.GetTemplateView(local10))->FindFieldById(0x2ee3);
    local20.GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        local31 = 1;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(local10))->FindFieldById(0x300e);
        return local30.ReadByte(field2, &local31);
    }
    return true;
}
