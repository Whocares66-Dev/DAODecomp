#include <setjmp.h>

void FUN_0090A580();
void FUN_0090A810();
void FUN_0090AD80();

struct jpeg_decompress_struct { int pad[5]; int unk14; };
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
extern "C" int jpeg_read_header(jpeg_decompress_struct*, int);
class GJPEGInputImpl_jpeglib {
    int pad0[2];
    jpeg_decompress_struct jpeg;
    char pad20[0x304 - 0x20];
    jmp_buf* unk304;
    char unk308, unk309;
public:
    int FUN_0090A960();
};
// Reads the JPEG header and handles a JPEG error.

namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct AllocatedObject { int FUN_0090AE50(int arg); };
struct ResultHolder { int pad[6]; int value; };
// Allocates and constructs the object stored at +0x18.

void jpeg_write_coefficients(void* data, int value);

class GJPEGOutputImpl_jpeglib {
public:
    int unk0;
    int unk1;
    int GJPEGOutputImpl_jpeglib_data;
    void vfunction3(int value);
};

struct Object {
    virtual void f0();
    virtual void AddRef(int);
    virtual void Release(int);
    virtual void fC();
    virtual int Get(int);
};
struct Pair { Object* object; int value; Pair(const Pair& p) throw() { if (p.object) p.object->AddRef(p.value); object = p.object; value = p.value; } ~Pair() throw() { if (object) object->Release(value); } };
struct Source { virtual void f0(); virtual Pair Get() throw(); };
struct Argument { int kind; Source* source; };
// Obtains a reference from an argument, reads its value, and releases it.

struct Entry { int next; unsigned hash; unsigned a, b; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct HashTable {
    Table* table;
    void FUN_0090BA30(unsigned);
    void FUN_0090B500(const unsigned* value, unsigned hash);
};
// Inserts a pair into the hash table, relocating a displaced entry when necessary.

struct GLock { void Lock(); void Unlock(); };
struct GEvent { void SetEvent(); };

struct Inner24 { int pad0; void FUN_0090F6E0(char*); };
struct Inner28 { void FUN_0090B410(int*); };
struct Owner {
    int pad0[4];
    GLock* lock;
    int state;
    int pad18;
    int value;
    int pad20;
    Inner24 inner24;
    GEvent event;
    void FUN_0090BCE0(char*);
};

// Updates the state and signals the associated event while holding the lock.

// From src/ThirdParty_Scaleform/0x0090A960_FUN_0090A960.cpp
// FUNCTION: 0x0090A960
int GJPEGInputImpl_jpeglib::FUN_0090A960() {
    if (!unk309) {
        if (setjmp(*unk304)) {
            jpeg_destroy(&jpeg);
            unk308 = 0;
            unk309 = 1;
            return 0;
        }
        if (jpeg.unk14 != 0xca)
            jpeg_read_header(&jpeg, 1);
        unk308 = 1;
        return 1;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090AE50_FUN_0090AE50.cpp
// FUNCTION: 0x0090AE50
void** __fastcall FUN_0090AE50(void** self, void*, void** ref) {
 self[5] = 0;
 if (ref) ((void (__thiscall *)(void*))((void**)ref[2])[0])(ref);
 if (self[5]) ((void (__fastcall *)(void*, int))((void**)((void**)self[5])[2])[1])(self[5], 0);
 self[5] = ref;
 self[2] = (void*)FUN_0090A580;
 self[3] = (void*)FUN_0090A810;
 self[4] = (void*)FUN_0090AD80;
 self[0] = self + 6;
 self[1] = (void*)0x1000;
 return self;
}

// From src/ThirdParty_Scaleform/0x0090AEB0_FUN_0090AEB0.cpp
// FUNCTION: 0x0090AEB0
void FUN_0090AEB0(ResultHolder* object, int arg)
{
    void* allocated = GMemory::Alloc(0x1018);
    int result;
    if (allocated != 0) result = ((AllocatedObject*)allocated)->FUN_0090AE50(arg);
    else result = 0;
    object->value = result;
}

// From src/ThirdParty_Scaleform/0x0090AF80_FUN_0090AF80.cpp
// FUNCTION: 0x0090AF80
void GJPEGOutputImpl_jpeglib::vfunction3(int value) {
    jpeg_write_coefficients(&GJPEGOutputImpl_jpeglib_data, value);
}

// From src/ThirdParty_Scaleform/0x0090B1A0_FUN_0090B1A0.cpp
// FUNCTION: 0x0090B1A0
int __stdcall FUN_0090B1A0(Argument* arg) throw() {
    Pair ref = !arg->kind ? arg->source->Get() : *(Pair*)((char*)arg->source + 0x1c);
    if (ref.object) return ref.object->Get(ref.value);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090B500_FUN_0090B500.cpp
// FUNCTION: 0x0090B500
void HashTable::FUN_0090B500(const unsigned* value, unsigned hash) {
    if (!table) FUN_0090BA30(8);
    else if (table->count * 5 > table->mask * 4 + 4) FUN_0090BA30(table->mask * 2 + 2);
    Table* current = table; ++*(volatile unsigned*)&current->count;
    unsigned index = *(volatile unsigned*)&hash; index &= current->mask;
    Table* t = table;
    Entry* e = &t->entries[index];
    int next = e->next;
    if (next == -2) {
        e->next = -1;
        e->a = value[0]; e->b = value[1]; e->hash = index;
        return;
    }
    unsigned freeIndex = index;
    do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != -2);
    Entry* freeEntry = &t->entries[freeIndex];
    if (e->hash == index) {
        if (freeEntry) { freeEntry->next = next; freeEntry->hash = e->hash; freeEntry->a = e->a; freeEntry->b = e->b; }
        e->a = value[0]; e->b = value[1]; e->next = freeIndex; e->hash = index;
    } else {
        Entry* previous = &t->entries[e->hash];
        while (previous->next != index) previous = &t->entries[previous->next];
        if (freeEntry) { freeEntry->next = next; freeEntry->hash = e->hash; freeEntry->a = e->a; freeEntry->b = e->b; }
        previous->next = freeIndex;
        e->a = value[0]; e->b = value[1]; e->next = -1; e->hash = index;
    }
}

// From src/ThirdParty_Scaleform/0x0090BCE0_FUN_0090BCE0.cpp
// FUNCTION: 0x0090BCE0
void Owner::FUN_0090BCE0(char* param_1) {
    GLock* lockAddress = (GLock*)((char*)this->lock + 0x14);
    lockAddress->Lock();
    this->state = 2;
    this->inner24.FUN_0090F6E0(param_1);
    ((Inner28*)((char*)this->lock + 0x28))->FUN_0090B410(&this->value);
    this->event.SetEvent();
    lockAddress->Unlock();
}
