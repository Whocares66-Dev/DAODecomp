namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    int size;
    unsigned int capacity;
    unsigned short* c_str();
    wstring& operator=(const wstring& other);
    void FUN_004C3F90(int n);
    wchar_t* Myptr() { return 8 <= capacity ? storage.ptr : storage.buf; }
};
}

class StringList {
public:
    char pad0[0x10];
    bool Contains(std::wstring* s);
};

class LodOwner {
public:
    char pad0[0x168];
    StringList lists[4];
};

namespace ECResMan {
class ResMan {
public:
    bool HasResource(std::wstring* name);
};
ResMan* __cdecl Manager();
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

class LodManager {
public:
    static char* __cdecl LevelOrderRow(int row);
};

extern std::wstring g_emptyString;

class AnimModelLods {
public:
    LodOwner* owner;
    int ModelFileForLevel(std::wstring* name, unsigned int level, std::wstring* out);
};

// FUNCTION: 0x00A67BE0
int AnimModelLods::ModelFileForLevel(std::wstring* name, unsigned int level, std::wstring* out)
{
    int result = -1;
    StringList* list = 0;
    if (level <= 3) {
        list = &owner->lists[level];
    }
    if (name->size != 0 && !(list != 0 && list->Contains(name))) {
        int* row = (int*)LodManager::LevelOrderRow(level);
        for (int id = 0; id < 4; id++) {
            ECBase::ECString::Format(out, (unsigned short*)L"%ls_%d.mmh", name->c_str(), row[id]);
            if (ECResMan::Manager()->HasResource(out)) {
                result = row[id];
                break;
            }
        }
        if (result == -1) {
            ECBase::ECString::Format(out, (unsigned short*)L"%ls.mmh", name->Myptr());
            if (!ECResMan::Manager()->HasResource(out)) {
                ECBase::ECString::Format(out, (unsigned short*)L"%ls_0.mmh", name->Myptr());
            }
            result = 0;
        }
        out->FUN_004C3F90(out->size - 4);
    } else {
        *out = g_emptyString;
    }
    return result;
}
