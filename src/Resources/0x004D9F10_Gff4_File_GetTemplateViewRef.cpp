// Candidate for 0x004D9F10 Gff4::File::GetTemplateViewRef. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
class File {
public:
    void* GetTemplateView(void* out, unsigned int index);
    void* GetTemplateViewRef(void* out, unsigned int index);
};
}

// FUNCTION: 0x004D9F10
void* Gff4::File::GetTemplateViewRef(void* out, unsigned int index) {
    GetTemplateView(out, index);
    return out;
}
