#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// StructReader.h carries private declarations for both view types.
#define TemplateView ReaderTemplateView
#define ImageView ReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
class SaveGame {
public:
    static bool __stdcall IsSupportedVersion(void* data, unsigned int size);
};

// FUNCTION: 0x00645510
bool __stdcall SaveGame::IsSupportedVersion(void* data, unsigned int size)
{
    static unsigned char s_acceptOldBuilds;
    struct { unsigned int base, size; } imageStorage;
    Gff4::ImageView& image = reinterpret_cast<Gff4::ImageView&>(imageStorage);
    image.unk0 = (unsigned int)data;
    image.unk4 = size;
    Gff4::StructReader root;

    Gff4::TemplateView tv;
    int minVer = -1;
    bool result;

    image.GetRootStructReader(&root);
    if (root.dataPtr == 0) goto fail;
    {
        void* fld = reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(&tv))->FindFieldById(0x3e84);
        Gff4::StructReader section = root.GetStructField(static_cast<Gff4::Field*>(fld));
        if (section.dataPtr == 0) goto fail;
        {
            data = (void*)minVer;
            void* f1 = reinterpret_cast<Gff4::TemplateView*>(section.GetTemplateView(&tv))->FindFieldById(0x4182);
            minVer = section.ReadDword((unsigned int*)f1, (unsigned int*)&data);
            data = (void*)0xffffffff;
            void* f2 = reinterpret_cast<Gff4::TemplateView*>(section.GetTemplateView(&tv))->FindFieldById(0x4183);
            int r2 = section.ReadDword((unsigned int*)f2, (unsigned int*)&data);
            *(unsigned char*)&data = 0;
            void* f3 = reinterpret_cast<Gff4::TemplateView*>(section.GetTemplateView(&tv))->FindFieldById(0x3e87);
            section.ReadByte(f3, (unsigned char*)&data);
            if (r2 == -1) goto fail;
            goto success;
fail:
            result = false;
            goto tail;
success:
            result = r2 >= 0;
            goto tail;
        }
    }
tail:
    if (!s_acceptOldBuilds && minVer < 0x1ff7) {
        return false;
    }
    return result;
}
