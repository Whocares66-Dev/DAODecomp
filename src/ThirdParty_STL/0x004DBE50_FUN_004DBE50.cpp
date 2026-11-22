#include "Gff4/Template.h"

namespace std {
template<> class vector<Gff4::Template, allocator<Gff4::Template> > {
public:
    void* operator=(vector* other);
};
}

// FUNCTION: 0x004DBE50
void FUN_004DBE50(Gff4::Template* first, Gff4::Template* end, Gff4::Template* source)
{
    if (first != end) {
        do {
            first->templateId = source->templateId;
            first->fieldCount = source->fieldCount;
            first->unk8 = source->unk8;
            first->unkC.v = source->unkC.v;
            *(std::vector<Gff4::Template>*)&first->fields = (std::vector<Gff4::Template>*)&source->fields;
            ++first;
        } while (first != end);
    }
}
