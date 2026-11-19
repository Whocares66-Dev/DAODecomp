namespace Gff4 {
class ImageView {
public:
    void GetTemplateView(void* out, unsigned int index);
    unsigned int unk0;
    unsigned int unk4;
};

class ListReader {
public:
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkC;
    Gff4::ImageView* GetElementTemplateView(void* out);
};
}

// FUNCTION: 0x004D5440
Gff4::ImageView* Gff4::ListReader::GetElementTemplateView(void* out)
{
    Gff4::ImageView view;
    view.unk0 = unk4;
    view.unk4 = unk8;
    view.GetTemplateView(out, unkC);
    return (Gff4::ImageView*)out;
}
