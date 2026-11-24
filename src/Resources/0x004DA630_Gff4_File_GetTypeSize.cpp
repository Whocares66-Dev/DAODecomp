#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/File.h"
namespace Gff4 {
unsigned int __cdecl GetPrimitiveSize(unsigned int type);




}

// FUNCTION: 0x004DA630
unsigned int Gff4::File::GetTypeSize(TypeWord typeWord)
{
    TemplateView buf;
    unsigned char c31 = (unsigned char)(typeWord.value >> 31);
    if ((c31 & 1) != 0) {
        return 4;
    }
    unsigned char c29 = (unsigned char)(typeWord.value >> 29);
    if ((c29 & 1) != 0) {
        bool r = (typeWord.value & 0xffff) == 0xffff;
        unsigned int s = r ? 8 : 4;
        return s;
    }
    unsigned short idx = (unsigned short)typeWord.value;
    unsigned char c30 = (unsigned char)(typeWord.value >> 30);
    if ((c30 & 1) != 0) {
        return GetTemplateView(&buf, idx)->GetStructSize();
    }
    return GetPrimitiveSize(idx);
}
