namespace Gff4 {
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type);

class File {
public:
    void* GetTemplateView(void* out, unsigned int index);
    unsigned int GetStructAlignment(void* view);
    unsigned int GetTypeAlignment(unsigned int typeWord);
};
}

// FUNCTION: 0x004DA5C0
unsigned int Gff4::File::GetTypeAlignment(unsigned int typeWord)
{
    int buf[4];
    unsigned char c31 = (unsigned char)(typeWord >> 31);
    if ((c31 & 1) == 0) {
        unsigned char c29 = (unsigned char)(typeWord >> 29);
        if ((c29 & 1) == 0) {
            unsigned char c30 = (unsigned char)(typeWord >> 30);
            if ((c30 & 1) != 0) {
                void* view = GetTemplateView(buf, typeWord & 0xffff);
                return GetStructAlignment(view);
            }
            return GetPrimitiveAlignment(typeWord & 0xffff);
        }
    }
    return 4;
}
