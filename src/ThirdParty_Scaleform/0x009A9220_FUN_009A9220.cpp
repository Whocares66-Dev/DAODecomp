#include <windows.h>

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct StringData {
    unsigned sizeAndFlags;
    unsigned unk4;
    LONG refs;
    char text[1];

    __forceinline void Release() {
        if (InterlockedExchangeAdd(&refs, -1) - 1 == 0)
            GMemory::Free(this);
    }
};

struct String {
    StringData* data;
    void FUN_0090F450(unsigned character);
    void FUN_0090F610(const char* text, unsigned length);
};

String* __fastcall FUN_0090F280(String* str);

class ScaleformObject {
public:
    void FUN_009A0C20(const char* text, unsigned length);
};

struct Entry {
    int type;
    const char* text;
    unsigned length;
};

struct Entries {
    Entry* data;
    unsigned count;

    __forceinline const Entry& operator[](unsigned index) const {
        return data[index];
    }
};

struct Objects {
    ScaleformObject** data;
    unsigned count;
};

// Builds a comma-separated font family list and applies it to each text format.
// FUNCTION: 0x009A9220
void __stdcall FUN_009A9220(Objects* objects, Entries* entries) {
    unsigned count = entries->count;
    String families;
    unsigned i = 0;
    FUN_0090F280(&families);

    while (i < count) {
        if ((families.data->sizeAndFlags & 0x7fffffff) > 0)
            families.FUN_0090F450(',');

        if ((*entries)[i].type == 2) {
            ++i;
            if (count < i + 1) {
                families.data->Release();
                return;
            }
        }

        int type = (*entries)[i].type;
        if (type != 0 && (type != 1 || (*entries)[i].length <= 2)) {
            families.data->Release();
            return;
        }
        const char* text = (*entries)[i].text;
        unsigned length = (*entries)[i].length;
        if (type == 1) {
            ++text;
            length -= 2;
        }
        families.FUN_0090F610(text, length);

        while (i < count && (*entries)[i++].type != 5) {
            // Skip the remaining tokens up to the next separator.
        }
    }

    for (unsigned j = 0; j < objects->count; ++j) {
        ScaleformObject** data = objects->data;
        const char* text = families.data->text;
        _WriteBarrier();
        data[j]->FUN_009A0C20(text, -1);
    }
    families.data->Release();
}
