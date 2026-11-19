namespace Gff4 {
class StructReader;
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class ImageView {
public:
    static StructReader* __stdcall GetRootStructReader(void* out);
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class AnimClip {
public:
    bool HasGobAnim();
};

// FUNCTION: 0x00A38F20
bool AnimClip::HasGobAnim()
{
    unsigned char local_21 = 0;
    int local_20[4];
    int local_10[4];
    Gff4::StructReader* r = Gff4::ImageView::GetRootStructReader(local_20);
    void* field = r->GetTemplateView(local_10)->FindFieldById(0xfa8);
    unsigned char v = r->ReadByte(field, &local_21);
    return v != 0;
}
