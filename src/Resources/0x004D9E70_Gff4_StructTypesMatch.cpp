struct Gff4 {
    struct TemplateView {
        unsigned int unk0, unk4, unk8, unk12;
        int GetLabel();
    };
    struct File {
        void* GetTemplateView(void* out, unsigned int index);
    };
    static bool __stdcall StructTypesMatch(void* fileA, unsigned int typeA, void* fileB, unsigned int typeB);
};

// FUNCTION: 0x004D9E70
bool __stdcall Gff4::StructTypesMatch(void* fileA, unsigned int typeA, void* fileB, unsigned int typeB)
{
    bool result = false;
    do {
        unsigned char hiA = (unsigned char)(typeA >> 30);
        if ((hiA & 1) == 0) {
            break;
        }
        unsigned char hiB = (unsigned char)(typeB >> 30);
        if ((hiB & 1) == 0) {
            break;
        }
        if (((typeA & 0xffff) != 0) || ((typeB & 0xffff) != 0)) {
            Gff4::TemplateView a;
            Gff4::TemplateView b;
            ((File*)fileA)->GetTemplateView(&a, typeA & 0xffff);
            ((File*)fileB)->GetTemplateView(&b, typeB & 0xffff);
            int la = a.GetLabel();
            int lb = b.GetLabel();
            if (la == -1) {
                break;
            }
            if (lb == -1) {
                break;
            }
            if (la != lb) {
                break;
            }
        }
        result = true;
    } while (0);
    return result;
}
