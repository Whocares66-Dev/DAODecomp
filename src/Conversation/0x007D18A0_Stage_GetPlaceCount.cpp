// Candidate for 0x007D1AF0 Stage::GetPlaceCount.

// Each reader header also defines partial versions of its sibling types.
// Give those partial definitions local names and use the owning headers below.
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#define ImageView ListElementImageView
#define StructReader ListElementStructReader
#include "Gff4/ListReader.h"
#undef StructReader
#undef ImageView

// StructReader.h declares its partial sibling types before its first class.
// Restore the owning types for the StructReader class declaration.
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#pragma push_macro("TemplateView")
#pragma push_macro("ImageView")
#pragma push_macro("ListReader")
#define TemplateView StructTemplateView
#define ImageView StructImageView
#define ListReader StructListReader
#define class __pragma(pop_macro("TemplateView")) __pragma(pop_macro("ImageView")) __pragma(pop_macro("ListReader")) class
#include "Gff4/StructReader.h"
#undef class

// Preserve the original inlined list construction using the header's fields.
static __forceinline Gff4::ListReader GetList(Gff4::StructReader& reader, Gff4::Field* field)
{
    Gff4::ListReader result;
    int offset = 0;
    if (field == 0 || (offset = *(int*)(reader.dataPtr + field->offset)) == -1) {
        result.first = 0;
        result.unk4 = 0;
        result.unk8 = 0;
        result.unkC = 0xffffffff;
    } else {
        result.first = (unsigned int*)((char*)reader.image + reader.image->dataBase + offset);
        result.unk4 = (unsigned int)reader.image;
        result.unk8 = reader.imageSize;
        result.unkC = (field->typeWord >> 16);
    }
    return result;
}

class Stage {
public:
    void* data;
    unsigned size;

    unsigned int GetPlaceCount();
};

// FUNCTION: 0x007D18A0
unsigned int Stage::GetPlaceCount()
{
    Gff4::StructReader local20;
    int local10[4];

    Gff4::ImageView* view = (Gff4::ImageView*)this;
    view->GetRootStructReader(&local20);
    Gff4::Field* field = (Gff4::Field*)local20.GetTemplateView(local10)->FindFieldById(0x2af8);
    Gff4::ListReader list = GetList(local20, field);
    if (list.first != 0)
        return *list.first;
    return 0;
}
