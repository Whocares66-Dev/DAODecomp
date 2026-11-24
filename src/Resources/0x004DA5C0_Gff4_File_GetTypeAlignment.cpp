#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
namespace Gff4 {
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type);


}

// FUNCTION: 0x004DA5C0
unsigned int Gff4::File::GetTypeAlignment(TypeWord typeWord)
{
    TemplateView buf;
    unsigned char c31 = (unsigned char)(typeWord.value >> 31);
    if ((c31 & 1) == 0) {
        unsigned char c29 = (unsigned char)(typeWord.value >> 29);
        if ((c29 & 1) == 0) {
            unsigned char c30 = (unsigned char)(typeWord.value >> 30);
            if ((c30 & 1) != 0) {
                void* view = GetTemplateView(&buf, typeWord.value & 0xffff);
                return GetStructAlignment(view);
            }
            return GetPrimitiveAlignment(typeWord.value & 0xffff);
        }
    }
    return 4;
}
