namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out);
    void * ReadStringPtr(void* field, void* defaultValue);
    int pad[4];
};
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class ImageView {
public:
    void GetRootStructReader(StructReader* out);
};
}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * GetVOBank();
};

// FUNCTION: 0x0068CFD0
void * Conversation::GetVOBank()
{
    void* defaultValue = &DAT_00adef14;
    Gff4::StructReader root;
    int tmp[4];
    reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
    void* field = ((Gff4::TemplateView*)root.GetTemplateView(tmp))->FindFieldById(0x2ee4);
    return root.ReadStringPtr(field, &defaultValue);
}
