#include "Gff4/Field.h"
// Candidate for 0x0075C1B0 Plots::GetPlotStruct.

#include "Gff4/ImageView.h"
// Keep the legacy helper declarations in these headers distinct from their
// full, independently verified classes.
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"

class Plots
{
public:
    Gff4::StructReader GetPlotStruct(unsigned int index);
};

// FUNCTION: 0x0075C1B0
Gff4::StructReader Plots::GetPlotStruct(unsigned int index)
{
    Gff4::StructReader root;
    ((Gff4::ImageView*)this)->GetRootStructReader(&root);
    int buf[4];
    Gff4::Field* fd = (Gff4::Field*)((Gff4::TemplateView*)root.GetTemplateView(buf))->FindFieldById(0x32d8);
    Gff4::ListReader list;
    unsigned int off;
    if (fd == 0 || (off = *(unsigned int*)(root.dataPtr + fd->unk08)) == 0xffffffff)
    {
        list.unk0 = 0;
        list.unk4 = 0;
        list.unk8 = 0;
        list.unkC = 0xffffffff;
    }
    else
    {
        unsigned int word = static_cast<unsigned short>(fd->typeWord);
        list.unk0 = (unsigned int)((char*)root.image + *(int*)((char*)root.image + 0x18) + off);
        list.unk4 = (unsigned int)root.image;
        list.unk8 = root.imageSize;
        list.unkC = word;
    }
    return list.GetStructElement(index);
}
