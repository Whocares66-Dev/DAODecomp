#include <intrin.h>
#include <new>
#include <string.h>

namespace OC3Ent {
namespace Face {

void* __cdecl FxAlloc(unsigned size);
void __cdecl FxFree(void* data, unsigned size);

struct FxString {
    char* data;
    unsigned capacity;
    unsigned length;

    ~FxString() {
        FxFree(data, capacity);
        data = 0;
        length = 0;
        capacity = 0;
    }

    __forceinline const char* c_str() {
        if (!data) {
            char* buffer = static_cast<char*>(FxAlloc(16));
            char* oldBuffer = data;
            data = buffer;
            unsigned oldCapacity = capacity;
            capacity = 16;
            memset(&length, 0, sizeof(length));
            FxFree(oldBuffer, oldCapacity);
        }
        data[length] = 0;
        return data;
    }
};

}
}

struct FaceString {
    char* data;
    unsigned size;

    FaceString(const char* text);
    __forceinline char* Release() {
        char* buffer = data;
        data = 0;
        return buffer;
    }

    __forceinline ~FaceString() {
        if (data) {
            OC3Ent::Face::FxFree(data, size);
            data = 0;
            size = 0;
        }
    }
};

__declspec(noinline) FaceString::FaceString(const char* text) {
    unsigned length = strlen(text);
    size = length + 1;
    data = static_cast<char*>(OC3Ent::Face::FxAlloc(length + 1));
    memcpy(data, text, length);
    data[length] = 0;
}

struct FxArrayStorage {
    int* data;
    unsigned capacity;
    unsigned count;
    void FUN_00A10B20(unsigned count);
};

struct Obj {
    FxArrayStorage storage;
    char unk0C[0xC];
    struct {
        unsigned unk0, unk4, unk8;
        unsigned count;
    } unk18;
    char unk28[0x638 - 0x28];
    Obj();
};

struct Interface {
    virtual bool f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual int f8();
};

struct FxTicker {
    Interface* object;
    int mode;
    int endian;
    bool enabled;
    unsigned version;
    char* str1;
    unsigned len1;
    char* str2;
    unsigned len2;
    unsigned unk24;
    Obj* obj;
    void (*callback)(float);
    float threshold;
    int counter;
    float archiveSize;

    FxTicker* FUN_00A0E270(char& value);
    FxTicker* FUN_00A0E350(unsigned& value);
    FxTicker* FUN_00A0E2E0(void* value);
    void FUN_00A08C00(char* buffer, unsigned length);

    __forceinline bool IsSaving() const {
        return mode == 4 || mode == 2 || mode == 3;
    }

    void FUN_00A0F8E0();
};

unsigned FUN_00A09F70();
unsigned FUN_00A09F80();
OC3Ent::Face::FxString FUN_00A09F90();
OC3Ent::Face::FxString FUN_00A09FC0();
void FUN_00A0F650(FxTicker*, void*);

// Opens the archive store and reads or writes its versioned header.
// FUNCTION: 0x00A0F8E0
void FxTicker::FUN_00A0F8E0() {
    new (obj = static_cast<Obj*>(OC3Ent::Face::FxAlloc(sizeof(Obj)))) Obj;
    if (!object)
        return;

    if (IsSaving()) {
        version = FUN_00A09F70();
        FaceString first(FUN_00A09F90().c_str());
        str1 = first.Release();
        len1 = first.size - 1;
        FaceString second(FUN_00A09FC0().c_str());
        str2 = second.Release();
        len2 = second.size - 1;
        unk24 = FUN_00A09F80();

        object->f2();
        if (!object->f0())
            return;
        enabled = true;

        char tag[4];
        tag[0] = 'B';
        tag[1] = 'I';
        tag[2] = 'O';
        if (!endian) {
            tag[3] = 'E';
            endian = 0;
        } else {
            tag[3] = 'B';
            endian = 1;
        }
        FUN_00A0E270(tag[0]);
        FUN_00A0E270(tag[1]);
        FUN_00A0E270(tag[2]);
        FUN_00A0E270(tag[3]);
        FUN_00A0E350(version);
        FUN_00A0E350(len1);
        FUN_00A08C00(str1, len1);
        FUN_00A0E350(len2);
        FUN_00A08C00(str2, len2);
        FUN_00A0E350(unk24);
        archiveSize = 0.0f;
        _ReadWriteBarrier();
        enabled = object->f0();
        return;
    }

    object->f1();
    if (object->f0())
        enabled = true;
    archiveSize = static_cast<float>(object->f8());
    if (archiveSize > 4.0f) {
        char tag[4];
        FUN_00A0E270(tag[0]);
        FUN_00A0E270(tag[1]);
        FUN_00A0E270(tag[2]);
        FUN_00A0E270(tag[3]);

        if ((tag[0] == 'F' && tag[1] == 'A' && tag[2] == 'C') ||
            (tag[0] == 'B' && tag[1] == 'I' && tag[2] == 'O')) {
            if (tag[3] != 'E' && tag[3] != 'B')
                goto invalidTag;
            if (tag[3] == 'E')
                endian = 0;
            else
                endian = 1;

            FUN_00A0E350(version);
            if (version > FUN_00A09F70()) {
                object->f3();
                archiveSize = 0.0f;
                _ReadWriteBarrier();
                enabled = object->f0();
                return;
            }

            if (version < 1700) {
                unsigned legacyVersion = 0;
                FUN_00A0E2E0(&legacyVersion);
            }
            FUN_00A0E350(len1);
            str1 = static_cast<char*>(OC3Ent::Face::FxAlloc(len1 + 1));
            FUN_00A08C00(str1, len1);
            str1[len1] = 0;

            if (version < 1700) {
                unsigned legacyVersion = 0;
                FUN_00A0E2E0(&legacyVersion);
            }
            FUN_00A0E350(len2);
            str2 = static_cast<char*>(OC3Ent::Face::FxAlloc(len2 + 1));
            FUN_00A08C00(str2, len2);
            str2[len2] = 0;

            FUN_00A0E350(unk24);
            if (version >= 1600) {
                FUN_00A0F650(this, &obj->unk18);
                obj->storage.FUN_00A10B20(obj->unk18.count);
            }
            goto updateStatus;
        } else {
        invalidTag:
            object->f3();
        }
    } else {
        object->f3();
    }
    archiveSize = 0.0f;
    _ReadWriteBarrier();
updateStatus:
    enabled = object->f0();
}
