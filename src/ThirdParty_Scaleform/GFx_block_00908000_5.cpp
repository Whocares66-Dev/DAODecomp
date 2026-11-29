#include <setjmp.h>

struct jpeg_decompress_struct;
extern "C" void jpeg_destroy(jpeg_decompress_struct *);
extern "C" unsigned jpeg_read_scanlines(jpeg_decompress_struct *, unsigned char **, unsigned);
class GJPEGInputImpl_jpeglib
{
    char pad0[8];
    char unk8[0x2fc];
    jmp_buf *unk304;
    char unk308, unk309;

  public:
    int FUN_0090AA70(unsigned char *row);
};
// Reads a JPEG scanline and handles decompression errors.

void *jpeg_std_error(void *);
void jpeg_CreateCompress(void *, int, int);
void FUN_0090AEB0(void *, void *);
extern "C" void jpeg_finish_compress(void *);
extern "C" void jpeg_destroy_compress(void *);
class GJPEGOutputImpl_jpeglib
{
  public:
    // Inlined into the scalar deleting destructor 0x0090AFC0.
    virtual ~GJPEGOutputImpl_jpeglib()
    {
        jpeg_finish_compress(&data);
        jpeg_destroy_compress(&data);
    }
    int pad0[1];
    struct Data
    {
        void *error;
        int pad[0x170 / 4 - 3];
        int unk170;
    } data;
    GJPEGOutputImpl_jpeglib(void *param);
};

struct GMemory
{
    static void __stdcall Free(void *ptr);
};

struct TableEntry
{
    int key;
    int value;
};

struct Table
{
    int unk0;
    unsigned count;
    TableEntry entries[1];
};

// Marks every entry of the table at *self empty (key -2), frees the table and
// clears *self.

// From src/ThirdParty_Scaleform/0x0090B000_FUN_0090B000.cpp
// FUNCTION: 0x0090B000
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(void *param)
{
    data.error = jpeg_std_error(&data.unk170);
    jpeg_CreateCompress(&data, 0x3e, 0x168);
    FUN_0090AEB0(&data, param);
}

// From src/ThirdParty_Scaleform/0x0090B3D0_FUN_0090B3D0.cpp
// FUNCTION: 0x0090B3D0
void __fastcall FUN_0090B3D0(Table **self)
{
    if (*self != 0)
    {
        unsigned i = 0;
        unsigned n = (*self)->count;
        do
        {
            if ((*self)->entries[i].key != -2)
                (*self)->entries[i].key = -2;
            i = i + 1;
        } while (i <= n);
        GMemory::Free(*self);
        *self = 0;
    }
}
