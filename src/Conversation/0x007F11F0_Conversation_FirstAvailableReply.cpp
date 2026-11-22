#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declarations bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView
namespace Gff4 {
class GenericRef {
public:
    void* image;
    unsigned int imageSize;
    unsigned int a;
    unsigned int b;
    void GetStructReader(void* out);
};


}

class Conversation {
public:
    char pad0[0x20];
    Gff4::ImageView dlgData;
    bool IsLineAvailable(unsigned int line);
    int FirstAvailableReply(unsigned int count, unsigned int* lines);
};

// FUNCTION: 0x007F11F0
int Conversation::FirstAvailableReply(unsigned int count, unsigned int* lines)
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int line = lines[i];
            Gff4::StructReader root;
            int tmp[4];
            reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
            void* field = reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(tmp))->FindFieldById(0x2ee2);
            int entry;
            int off = 0;
            void* refImage;
            unsigned int refSize;
            if (field == 0 || (off = *(int*)((char*)root.dataPtr + *(int*)((char*)field + 8))) == -1) {
                entry = 0;
                refImage = 0;
                refSize = 0;
            } else {
                entry = (int)root.image + *(int*)((char*)root.image + 0x18) + off;
                refImage = root.image;
                refSize = root.imageSize;
            }
            Gff4::GenericRef ref;
            Gff4::StructReader local30;
            int tmp2[4];
            unsigned int a = *(unsigned int*)(entry + 8 + line * 8);
            ref.image = refImage;
            unsigned short b = *(unsigned short*)(entry + 4 + line * 8);
            ref.b = b;
            ref.imageSize = refSize;
            ref.a = a;
            ref.GetStructReader(&local30);
            Gff4::TemplateView* view = reinterpret_cast<Gff4::TemplateView*>(local30.GetTemplateView(tmp2));
            if (view->GetLabel() == 0x594c5052 && IsLineAvailable(line)) {
                return (int)line;
            }
            i++;
        } while (i < count);
    }
    return -1;
}
