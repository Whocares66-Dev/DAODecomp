#include <windows.h>

namespace std {
struct wstring {
    int unk0[7];
    wstring();
    ~wstring();
};
}

struct FMODEventSystem;
typedef int (__stdcall *FMODLoadFn)(FMODEventSystem* self, const char* name, unsigned flags, int* out);
typedef int (__stdcall *FMODGetCountFn)(FMODEventSystem* self, int* out);
typedef int (__stdcall *FMODGetIdFn)(FMODEventSystem* self, int index, int* out);

struct FMODEventSystemVtbl {
    void* slots[17];
};

struct FMODEventSystem {
    FMODEventSystemVtbl* vtbl;
};

extern FMODEventSystem* g_fmodEventSystem;

namespace EclipsePrivate {
class CContentRenderer {
public:
    virtual ~CContentRenderer();
private:
    char pad4[0x3c];
};

class CContentRenderer_FMOD : public CContentRenderer {
public:
    bool LoadAudioCategories();
    void AddCategory(int id);
private:
    int unk40;
    int unk44;
    std::wstring names[3];
    char unk9C;
};
}

// FUNCTION: 0x005C5280
bool EclipsePrivate::CContentRenderer_FMOD::LoadAudioCategories()
{
    int result = ((FMODLoadFn)g_fmodEventSystem->vtbl->slots[9])(g_fmodEventSystem, "audio_categories.fev", 0, &unk44);
    if (unk44 != 0 && result == 0) {
        int count = result;
        if (((FMODGetCountFn)g_fmodEventSystem->vtbl->slots[16])(g_fmodEventSystem, &count) == 0) {
            for (int i = 0; i < count; ++i) {
                int id;
                if (((FMODGetIdFn)g_fmodEventSystem->vtbl->slots[15])(g_fmodEventSystem, i, &id) == 0) {
                    AddCategory(id);
                }
            }
            return true;
        }
    }
    return false;
}
