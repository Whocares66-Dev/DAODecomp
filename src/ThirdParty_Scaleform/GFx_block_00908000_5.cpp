#include "gfx/GMemory.h"
#include "GJPEGSystem_jpeglib.h"
#include <setjmp.h>

void *jpeg_std_error(void *);
void jpeg_CreateCompress(void *, int, int);
void FUN_0090AEB0(void *, void *);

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
    CInfo.err = jpeg_std_error(&JErr);
    jpeg_CreateCompress(&CInfo, 0x3e, 0x168);
    FUN_0090AEB0(&CInfo, param);
}
