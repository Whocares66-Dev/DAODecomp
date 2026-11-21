#include <string.h>
#pragma pack(push, 4)
struct GASValue { unsigned char type; char pad[3]; double number; void FUN_00983360(); };
#pragma pack(pop)
struct GASObject { char pad[0x20]; void* unk20; bool FUN_009C7860(void*, void*, GASValue*); };
struct GASBitmapData : GASObject { bool FUN_009A5210(void*, const char***, GASValue*); };
struct Image { virtual void unused(); virtual unsigned width(); virtual unsigned height(); };
struct Bitmap { char pad[12]; Image* image; };
// Retrieves bitmap dimensions or delegates property lookup.
// FUNCTION: 0x009A5210
bool GASBitmapData::FUN_009A5210(void* a, const char*** name, GASValue* value) {
    Bitmap* bitmap = (Bitmap*)unk20;
    if (bitmap) {
        if (strcmp(**name, "width") == 0) {
            Image* image = bitmap->image;
            unsigned n = image ? image->width() : 0;
            if (value->type >= 5) value->FUN_00983360();
            value->type = 3;
            value->number = (double)n;
            return true;
        }
        if (strcmp(**name, "height") == 0) {
            Image* image = bitmap->image;
            unsigned n = image ? image->height() : 0;
            if (value->type >= 5) value->FUN_00983360();
            value->type = 3;
            value->number = (double)n;
            return true;
        }
    }
    return FUN_009C7860(a, name, value);
}


