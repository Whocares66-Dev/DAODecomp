#include <setjmp.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>

int __cdecl __vsnprintf_s(char* dst, size_t size, size_t maxCount, const char* format, va_list args);

struct Inner90A570 { int pad0[8]; unsigned char flag20; };
struct Outer90A570 { int pad0[6]; Inner90A570* field18; };

struct ScaleformBuffer {
    int* data;
};

struct ScaleformObject {
    int pad00[6];
    ScaleformBuffer* buffer;
};

// JPEG decoder entry: setjmp guard around jpeg_read_header; on longjmp, destroys the decoder and fails.
struct JpegSetjmpOwner {
    char pad0[0x14c];
    int* setjmpBuffer;   // jmp_buf pointer at +0x14c
};

void jpeg_destroy(void* cinfo);
void jpeg_read_header(void* cinfo, int requireImage);

struct jpeg_decompress_struct { char pad[0x14]; int unk14; };
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
extern "C" int jpeg_read_header(jpeg_decompress_struct*, int);
extern "C" int jpeg_start_decompress(jpeg_decompress_struct*);
class GJPEGInputImpl_jpeglib {
public:
    char pad0[8];
    jpeg_decompress_struct jpeg;
    char pad20[0x304-0x20];
    jmp_buf* unk304;
    char unk308, unk309;
    int FUN_0090A6B0();
};
// Starts JPEG decompression, handling a library error through the jump buffer.

struct FileVTable { void* unk[10]; unsigned (__thiscall *read)(void*, unsigned char*, unsigned); };
struct File { FileVTable* vtable; };
struct Source { unsigned char* next; unsigned count; char pad[20]; File* file; unsigned char start; unsigned char buffer[4096]; };
struct Decompress { char pad[24]; Source* source; };

typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual int f24(void*, int);
} Stream;
typedef struct { char* unk0; int unk4; int unk8; int unkC; int unk10; Stream* unk14; char unk18[4096]; } Buffer;
typedef struct { int pad0[6]; Buffer* unk18; } Input;
// Reads a 4096-byte block into the buffer and resets its cursor on success.

namespace GMemory { void* __stdcall Alloc(unsigned int size); }

struct AllocatedObject {
    void* FUN_0090AB80(int value);
};

struct ResultHolder {
    int pad[6];
    void* value;
};

// Allocates and initializes the object, then stores it at output offset 0x18.

struct jpeg_error_mgr { int unk[1]; };
struct jpeg_compress_struct {
    jpeg_error_mgr* err;
    int unk04[6];
    int image_width, image_height, input_components, in_color_space;
    int unk2c[(0x168-0x2c)/4];
};
struct ResultHolder;
extern "C" jpeg_error_mgr* jpeg_std_error(jpeg_error_mgr*);
extern "C" void jpeg_CreateCompress(jpeg_compress_struct*, int, int);
extern "C" void jpeg_set_defaults(jpeg_compress_struct*);
extern "C" void jpeg_start_compress(jpeg_compress_struct*, int);
void FUN_0090AEB0(ResultHolder*, int);
void FUN_009F7100(jpeg_compress_struct*, int, int);
class GJPEGOutputImpl_jpeglib {
public:
    virtual ~GJPEGOutputImpl_jpeglib();
    int unk04;
    jpeg_compress_struct cinfo;
    jpeg_error_mgr error;
    GJPEGOutputImpl_jpeglib(int, int, int, int);
};
// Initializes a JPEG compressor for the output stream.

// From src/ThirdParty_Scaleform/0x0090A570_FUN_0090A570.cpp
// FUNCTION: 0x0090A570
void FUN_0090A570(Outer90A570* p)
{
    p->field18->flag20 = 1;
}

// From src/ThirdParty_Scaleform/0x0090A580_FUN_0090A580.cpp
// FUNCTION: 0x0090A580
void FUN_0090A580(ScaleformObject* object)
{
    ScaleformBuffer* buffer = object->buffer;
    volatile int* base = (volatile int*)buffer;
    base[0] = (int)(base + 6);
    base[1] = 0x1000;
}

// From src/ThirdParty_Scaleform/0x0090A5F0_FUN_0090A5F0.cpp
// FUNCTION: 0x0090A5F0
int FUN_0090A5F0(void* cinfo, JpegSetjmpOwner* owner, int requireImage)
{
    if (setjmp(owner->setjmpBuffer) != 0) {
        jpeg_destroy(cinfo);
        return 0;
    }
    jpeg_read_header(cinfo, requireImage);
    return 1;
}

// From src/ThirdParty_Scaleform/0x0090A640_FUN_0090A640.cpp
// FUNCTION: 0x0090A640
void FUN_0090A640(void** context)
{
    char message[200];
    char* p = (char*)*context;
    (*(void (__cdecl **)(void**, char*))(p + 0xc))(context, message);
    strcpy_s(p + 0x84, 200, message);
    longjmp(**(jmp_buf**)(p + 0x14c), 1);
}

// From src/ThirdParty_Scaleform/0x0090A6B0_FUN_0090A6B0.cpp
// FUNCTION: 0x0090A6B0
int GJPEGInputImpl_jpeglib::FUN_0090A6B0() {
    if (!unk309) {
        if (setjmp(*unk304)) {
            jpeg_destroy(&jpeg);
            unk308 = 0;
            unk309 = 1;
            return 0;
        }
        if (jpeg.unk14 != 0xca) jpeg_read_header(&jpeg, 1);
        jpeg_start_decompress(&jpeg);
        unk308 = 1;
        return 1;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090A760_fill_input_buffer.cpp
// FUNCTION: 0x0090A760
bool fill_input_buffer(Decompress* c) {
    Source* s = c->source;
    unsigned char* buffer = s->buffer;
    unsigned n = s->file->vtable->read(s->file, buffer, 4096);
    if (n <= 0) {
        if (s->start) return false;
        buffer[0] = 0xff;
        s->buffer[1] = 0xd9;
        n = 2;
    }
    if (s->start && n >= 4 && buffer[0] == 0xff && s->buffer[1] == 0xd9 && s->buffer[2] == 0xff && s->buffer[3] == 0xd8) {
        s->buffer[1] = 0xd8;
        s->buffer[3] = 0xd9;
    }
    s->next = buffer;
    s->count = n;
    s->start = 0;
    return true;
}

// From src/ThirdParty_Scaleform/0x0090A810_FUN_0090A810.cpp
// FUNCTION: 0x0090A810
bool FUN_0090A810(Input* input) {
    Buffer* buffer = input->unk18;
    if (buffer->unk14->f24(buffer->unk18, 0x1000) != 0x1000) return false;
    buffer->unk0 = buffer->unk18;
    buffer->unk4 = 0x1000;
    return true;
}

// From src/ThirdParty_Scaleform/0x0090ABF0_FUN_0090ABF0.cpp
// FUNCTION: 0x0090ABF0
void FUN_0090ABF0(ResultHolder* out, int value)
{
    void* p = GMemory::Alloc(0x1024);
    void* result;
    if (p != 0) {
        result = ((AllocatedObject*)p)->FUN_0090AB80(value);
    } else {
        result = 0;
    }
    out->value = result;
}

// From src/ThirdParty_Scaleform/0x0090AEE0_FUN_0090AEE0.cpp
// FUNCTION: 0x0090AEE0
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(int stream, int width, int height, int quality) {
    cinfo.err = jpeg_std_error(&error);
    jpeg_CreateCompress(&cinfo, 0x3e, 0x168);
    FUN_0090AEB0(reinterpret_cast<ResultHolder*>(&cinfo), stream);
    cinfo.image_width = width;
    cinfo.image_height = height;
    cinfo.input_components = 3;
    cinfo.in_color_space = 2;
    jpeg_set_defaults(&cinfo);
    FUN_009F7100(&cinfo, quality, 1);
    jpeg_start_compress(&cinfo, 1);
}

// From src/ThirdParty_Scaleform/0x0090B0D0_FUN_0090B0D0.cpp
// FUNCTION: 0x0090B0D0
int __cdecl FUN_0090B0D0(char* dst, size_t size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return __vsnprintf_s(dst, size, (size_t)-1, format, args);
}

// From src/ThirdParty_Scaleform/0x0090B0F0_FUN_0090B0F0.cpp
// FUNCTION: 0x0090B0F0
void __fastcall FUN_0090B0F0(int* context) {
    if (context[0]) {
        int* object = (int*)context[0];
        typedef void (__thiscall *Method)(int*, int);
        ((Method)(*(int**)object)[2])(object, context[1]);
    }
}
