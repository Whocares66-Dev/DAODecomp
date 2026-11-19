namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out, unsigned int fieldId);
    void * MakeListReader(void* out, void* field);
    int pad[4];
};
class TemplateView {
public:
    void * FindFieldById();
};
class ImageView {
public:
    void GetRootStructReader(StructReader* out);
};
}

class Conversation {
public:
    unsigned int GetStartingListCount();
};

// FUNCTION: 0x007EF4C0
unsigned int Conversation::GetStartingListCount()
{
    int list[2];
    Gff4::StructReader root;
    int tmp[4];
    reinterpret_cast<Gff4::ImageView*>(this)->GetRootStructReader(&root);
    void* view = root.GetTemplateView(tmp, 0x2ee0);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    root.MakeListReader(list, field);
    if (list[0] != 0 && list[1] != -1)
    {
        return *(unsigned int*)(list[1] + list[0]);
    }
    return 0;
}
