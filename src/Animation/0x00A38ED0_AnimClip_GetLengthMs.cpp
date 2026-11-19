namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
};
class ImageView {
public:
    static StructReader* __stdcall GetRootStructReader(void* out);
};
}

class AnimClip {
public:
    int GetLengthMs();
};

// FUNCTION: 0x00A38ED0
int AnimClip::GetLengthMs()
{
    float local24 = 0.0f;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = Gff4::ImageView::GetRootStructReader(local20);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0xfa9);
    return (int)(reader->ReadFloat(field, &local24) * 1000.0);
}
