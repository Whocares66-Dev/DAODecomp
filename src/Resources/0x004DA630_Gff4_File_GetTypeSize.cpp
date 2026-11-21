#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
unsigned int __cdecl GetPrimitiveSize(unsigned int type);



class File {
public:
    void* GetTemplateView(void* out, unsigned int index);
    unsigned int GetTypeSize(unsigned int typeWord);
};
}

// FUNCTION: 0x004DA630
unsigned int Gff4::File::GetTypeSize(unsigned int typeWord)
{
    int buf[4];
    unsigned char c31 = (unsigned char)(typeWord >> 31);
    if ((c31 & 1) != 0) {
        return 4;
    }
    unsigned char c29 = (unsigned char)(typeWord >> 29);
    if ((c29 & 1) != 0) {
        bool r = (typeWord & 0xffff) == 0xffff;
        unsigned int s = r ? 8 : 4;
        return s;
    }
    unsigned short idx = (unsigned short)typeWord;
    unsigned char c30 = (unsigned char)(typeWord >> 30);
    if ((c30 & 1) != 0) {
        void* view = GetTemplateView(buf, idx);
        return ((TemplateView*)view)->GetStructSize();
    }
    return GetPrimitiveSize(idx);
}
