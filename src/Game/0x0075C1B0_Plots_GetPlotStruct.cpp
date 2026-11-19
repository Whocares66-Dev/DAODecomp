// Candidate for 0x0075C1B0 Plots::GetPlotStruct.

namespace Gff4
{
    struct FieldDesc
    {
        int unk0;
        unsigned short word4;
        unsigned short pad6;
        int offset8;
    };

    class TemplateView
    {
    public:
        FieldDesc* FindFieldById(unsigned int fieldId);
    };

    struct StructReader
    {
        char* image;
        unsigned int size;
        unsigned int unk8;
        char* dataPtr;
        TemplateView* GetTemplateView(void* out);
    };

    class ImageView
    {
    public:
        void* GetRootStructReader(void* out);
    };

    class ListReader
    {
    public:
        int pos;
        char* data;
        unsigned int unkC;
        unsigned int word;
        void GetStructElement(void* out, unsigned int index);
    };
}

class Plots
{
public:
    void* GetPlotStruct(void* out, unsigned int index);
};

// FUNCTION: 0x0075C1B0
void* Plots::GetPlotStruct(void* out, unsigned int index)
{
    Gff4::StructReader root;
    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    int buf[4];
    Gff4::FieldDesc* fd = root.GetTemplateView(buf)->FindFieldById(0x32d8);
    Gff4::ListReader list;
    unsigned int off;
    if (fd == 0 || (off = *(unsigned int*)(root.dataPtr + fd->offset8)) == 0xffffffff)
    {
        list.pos = 0;
        list.data = 0;
        list.unkC = 0;
        list.word = 0xffffffff;
    }
    else
    {
        unsigned int word = fd->word4;
        list.pos = (int)(root.image + *(int*)(root.image + 0x18) + off);
        list.data = root.image;
        list.unkC = root.size;
        list.word = word;
    }
    list.GetStructElement(out, index);
    return out;
}
