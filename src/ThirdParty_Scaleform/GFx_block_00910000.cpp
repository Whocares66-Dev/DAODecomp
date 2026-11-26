#include <string.h>
#include <stdarg.h>

void FUN_009105B0(int logger, const char* message);

namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Holder { int pad[12]; float* unk30; void FUN_009100F0(float* p); };

// Copies rectangle origin and computes its dimensions, allocating storage if needed.

struct Buffer { char pad0[0x15]; unsigned char flag; char pad16[0x12]; int cursor; int end; char pad30[4]; unsigned char* data; void FUN_00915C40(int n); };
struct Reader { char pad0[0x30]; Buffer embedded; char pad310[0x310 - 0x30 - sizeof(Buffer)]; Buffer* current; unsigned int FUN_009101C0(); };
// Reads four bytes from the active stream in little-endian order.

namespace GMemory { void __stdcall Free(void*); }
void* __fastcall FUN_009169A0(void*);
// Obtains a buffer, forwards it to one of two receivers, and frees it.

namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }

// Resizes the buffer according to its encoded capacity flags.

struct Logger {
    virtual void vf0();
    virtual void Log(int level, int msg, void* args);
};
struct Stub {
    Logger* GetDword_0x4();
    bool FUN_00915af0();
};

// Logs a message through the logger of the object if enabled (varargs forwarded).

// Dispatches message 0x10 to the listener reached through the adjusted object.
struct Listener {
    virtual void vf0();
    virtual void OnMessage(int msg, int arg, void* args);
};
struct Inner { char pad[0x14]; Listener* listener; };
struct Outer { char pad[0x18]; Inner* inner; };

struct Resource { virtual void unused(); virtual int load(int); };
struct Context { char pad[0x2c]; Resource* resource; };
struct Stream { char pad[0x10]; int value; };
struct State { char pad0[0x18]; Context* context; char log[0x14]; Stream stream; char pad44[0x270]; int result; char pad2b8[0x58]; Stream* streamPtr; };
struct Input { int pad[2]; int count; };
void FUN_00910580(char*, const char*, ...);
void __fastcall FUN_00915D30(Stream*);
// Loads JPEG data through the installed JPEG system when input is present.

__forceinline bool High(unsigned mode) { return (mode >> 1) & 1; }
namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_009104C0(void**, void*, unsigned);
// Updates the element count and adjusts or releases the allocation.

struct Sink {
    virtual void vf0();
    virtual void vfv(int a, int b, va_list args);
};

// Forwards a printf-style call (a, b, ...) to virtual slot 1 with the variadic arguments as a va_list.

// From src/ThirdParty_Scaleform/0x009100F0_FUN_009100F0.cpp
// FUNCTION: 0x009100F0
void Holder::FUN_009100F0(float* p) {
    if (!unk30) unk30 = (float*)GMemory::Alloc(0x10);
    float* dst = unk30;
    dst[0] = p[0];
    dst[1] = p[1];
    dst[2] = p[2] - p[0];
    dst[3] = p[3] - p[1];
}

// From src/ThirdParty_Scaleform/0x009101C0_FUN_009101C0.cpp
// FUNCTION: 0x009101C0
unsigned int Reader::FUN_009101C0() {
    Buffer* b = current;
    if (!b) b = &embedded;
    b->flag = 0;
    if (b->end - b->cursor < 4) b->FUN_00915C40(4);
    int pos = b->cursor;
    unsigned char* data = b->data;
    unsigned char* p = data + pos;
    unsigned int value = (((p[3] << 8) | p[2]) << 16) | (b->data[pos + 1] << 8) | b->data[pos];
    b->cursor = pos + 4;
    return value;
}

// From src/ThirdParty_Scaleform/0x009102F0_FUN_009102F0.cpp
// FUNCTION: 0x009102F0
void __stdcall FUN_009102F0(char* p, int unused)
{
    void* context = *(void**)(p + 0x310);
    if (!context) context = p + 0x30;
    void* buffer = FUN_009169A0(context);
    void* value = *(void**)(*(char**)(p + 0x18) + 0x14);
    if (*(int*)(p + 0x2e4) == 1) {
        void* obj = *(void**)(p + 0x2e8);
        (*(void (__thiscall **)(void*, void*, void*))(*(char***)obj + 0x0e))(obj, buffer, value);
    } else {
        void* obj = *(void**)(p + 0x28);
        (*(void (__thiscall **)(void*, void*, void*))(*(char***)obj + 1))(obj, buffer, value);
    }
    GMemory::Free(buffer);
}

// From src/ThirdParty_Scaleform/0x009104C0_FUN_009104C0.cpp
// FUNCTION: 0x009104C0
void __fastcall FUN_009104C0(void** self, void*, unsigned size) {
    unsigned v = ((unsigned*)self)[2];
    unsigned flags = v >> 30;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || size >= (v & 0x3fffffff)) && (!(flags & 1) || size)) {
        ((unsigned*)self)[2] = (v & 0xc0000000) | size;
        void* p = self[0];
        if (!size) {
            if (p) GMemory::Free(p);
            self[0] = 0;
        } else if (p) {
            self[0] = GMemory::Realloc(p, size);
        } else {
            self[0] = GMemory::Alloc(size);
            memset(self[0], 0, size);
        }
    }
}

// From src/ThirdParty_Scaleform/0x00910540_FUN_00910540.cpp
// FUNCTION: 0x00910540
void FUN_00910540(Stub* s, int msg, ...)
{
    if (s->FUN_00915af0()) {
        Logger* l = s->GetDword_0x4();
        if (l)
            l->Log(0x30, msg, (&msg) + 1);
    }
}

// From src/ThirdParty_Scaleform/0x00910580_FUN_00910580.cpp
// FUNCTION: 0x00910580
void FUN_00910580(char* p, int a, int b)
{
    Outer* o = p ? (Outer*)(p - 0x1c) : 0;
    Listener* l = o->inner->listener;
    if (l)
        l->OnMessage(0x10, a, &b);
}

// From src/ThirdParty_Scaleform/0x009105E0_FUN_009105E0.cpp
// FUNCTION: 0x009105E0
void FUN_009105E0(char* p, int arg, int extra)
{
    char* base = p ? p - 0x1c : 0;
    char* sub = base + 0x1c;
    char* object = sub ? sub - 0x1c : 0;
    if ((object[0x20] & 1) != 0) {
        void* iface = *(void**)(*(char**)(base + 0x18) + 0x14);
        if (iface) {
            typedef void (__thiscall *Method)(void*, int, int, int*);
            (*(Method**)iface)[1](iface, 0x30, arg, &extra);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009106D0_FUN_009106D0.cpp
// FUNCTION: 0x009106D0
void __stdcall FUN_009106D0(float* out)
{
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 0.0f;
}

// From src/ThirdParty_Scaleform/0x00910700_FUN_00910700.cpp
// FUNCTION: 0x00910700
void __stdcall FUN_00910700(State* state, Input* input) {
    Resource* resource = state->context->resource;
    if (!resource) {
        FUN_00910580(state->log, "Error: Jpeg System is not installed - can't load jpeg image data\n");
        return;
    }
    if (input->count > 0) {
        Stream* stream = state->streamPtr;
        if (!stream) stream = &state->stream;
        FUN_00915D30(stream);
        int value = stream->value;
        state->result = resource->load(value);
    }
}

// From src/ThirdParty_Scaleform/0x009113C0_FUN_009113C0.cpp
// FUNCTION: 0x009113C0
void __stdcall FUN_009113C0(int param_1, int param_2)
{
    FUN_009105B0(param_1 + 0x1c, "Deprecated tag 1004 - DefineGradientMapLoader encountered, ignored\n");
}

// From src/ThirdParty_Scaleform/0x00911590_FUN_00911590.cpp
// FUNCTION: 0x00911590
void __fastcall FUN_00911590(void** self, void*, unsigned count)
{
    unsigned flags = (unsigned)self[2];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = (void*)count;
    if (!count) {
        unsigned mode = flags >> 30;
        if (!mode || (!High(mode) || capacity <= 0) && !(mode & 1)) {
            self[2] = (void*)(flags & 0xc0000000);
            if (self[0]) GMemory::Free(self[0]);
            self[0] = 0;
        }
    } else if (count > capacity || count <= (capacity >>= 1)) {
        FUN_009104C0(self, (void*)capacity, count + (count >> 2));
    }
}

// From src/ThirdParty_Scaleform/0x009131F0_FUN_009131F0.cpp
// FUNCTION: 0x009131F0
void FUN_009131F0(Sink* s, int a, int b, ...)
{
    va_list args;
    va_start(args, b);
    s->vfv(a, b, args);
}
