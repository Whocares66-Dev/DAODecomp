// Candidate for 0x00A2AE90 Gff4::FlatRef::GetTemplateView. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {

struct File {
    void* GetTemplateView(void* out, unsigned int index);
};

struct FlatRef {
    File* file;
    unsigned int index;
    void* GetTemplateView(void* out);
};

}

// FUNCTION: 0x00A2AE90
void* Gff4::FlatRef::GetTemplateView(void* out) {
    file->GetTemplateView(out, index);
    return out;
}
