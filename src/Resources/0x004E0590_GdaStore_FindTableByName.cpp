#include <windows.h>

class C2DASource;
class String;

extern wchar_t DAT_00ADEE0C[];

namespace std {
class wstring {
public:
    int pad0[7];
    ~wstring();
};

template<class K, class V>
struct map {
    int pad0;
    int* head;
    int pad1;
    int* find(void* out, void* key);
    void** FUN_004DFE40(void* key);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ::String Trim(wchar_t* chars);
    unsigned int Crc32();
};
}

class String : public std::wstring {
public:
    ECBase::ECString ToLowerAscii();
};

void _invalid_parameter_noinfo();

class GdaStore {
public:
    int pad0[5];
    std::map<unsigned int, int> nameMap;
    bool FUN_004DF700(void* key);
    void** FUN_004DFE40(void* key);
    void* FindTableByName(void* name);
};

// FUNCTION: 0x004E0590
void* GdaStore::FindTableByName(void* name)
{
    if (*(int*)((char*)name + 0x14) != 0) {
        name = (void*)((ECBase::ECString*)name)->Trim(DAT_00ADEE0C).ToLowerAscii().Crc32();
        std::map<unsigned int, int>* m = &this->nameMap;
        void* head = m->head;
        int iter[2];
        int* it = m->find(iter, &name);
        if (it[0] == 0 || it[0] != (int)m)
            _invalid_parameter_noinfo();
        if (it[1] != (int)head)
            return *m->FUN_004DFE40(&name);
        if (FUN_004DF700(&name))
            return *FUN_004DFE40(&name);
    }
    return 0;
}
