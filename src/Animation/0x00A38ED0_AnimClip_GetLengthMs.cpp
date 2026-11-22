#include "Gff4/TemplateView.h"
#include "Gff4/ImageView.h"

// StructReader.h embeds older definitions of both views. Rename only those
// definitions so its member declarations still refer to the verified views.
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#pragma push_macro("class")
#pragma push_macro("TemplateView")
#pragma push_macro("ImageView")
#define TemplateView StructReaderLegacyTemplateView
#define ImageView StructReaderLegacyImageView
#define class __pragma(pop_macro("TemplateView")) __pragma(pop_macro("ImageView")) __pragma(pop_macro("class")) class
#include "Gff4/StructReader.h"

class AnimClip {
public:
    int GetLengthMs();
};

// FUNCTION: 0x00A38ED0
int AnimClip::GetLengthMs()
{
    float local24 = 0.0f;
    Gff4::StructReader local20;
    Gff4::TemplateView local10;
    Gff4::ImageView* image = reinterpret_cast<Gff4::ImageView*>(this);
    Gff4::StructReader* reader = static_cast<Gff4::StructReader*>(image->GetRootStructReader(&local20));
    void* field = reader->GetTemplateView(&local10)->FindFieldById(0xfa9);
    return (int)(reader->ReadFloat(field, &local24) * 1000.0);
}

