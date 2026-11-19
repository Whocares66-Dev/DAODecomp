namespace Gff4 {
struct ImageView {
    void GetTemplateView(void* out, unsigned int id);
};
struct StructReader {
    char pad0[8];
    unsigned int typeIndex;
    void* dataPtr;
    void* GetTemplateView(void* out);
};
}

namespace Stub {
struct Stub {
    void* GetQword_0x0(void* out);
};
}

// FUNCTION: 0x004D54D0
void* Gff4::StructReader::GetTemplateView(void* out)
{
    struct Q { int lo, hi; } q;
    ((ImageView*)((Stub::Stub*)this)->GetQword_0x0(&q))->GetTemplateView(out, typeIndex);
    return out;
}
