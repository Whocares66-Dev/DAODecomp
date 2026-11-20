namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

class TlkFile {
public:
    void* FindString(unsigned int strref);
};

struct TlkEntry {
    TlkFile* file;
    int unk4;
    int unk8;
};

class CTlkTable {
public:
    static TlkEntry s_defaultEntry;
    bool GetString(unsigned int strref, ECBase::ECString* out, int unused);
    __forceinline unsigned Size() { int b = begin; return b ? (end - b) / 12 : 0; }
    char pad0[0x28];
    volatile int begin;
    volatile int end;
};

TlkEntry CTlkTable::s_defaultEntry;

// FUNCTION: 0x004E4990
bool CTlkTable::GetString(unsigned int strref, ECBase::ECString* out, int unused)
{
    unsigned int i = 0;
    int off = 0;
    while (i < Size()) {
        unsigned count = Size();
        TlkEntry* p = i < count ? (TlkEntry*)(begin + off) : &s_defaultEntry;
        const wchar_t* pw = (const wchar_t*)p->file->FindString(strref);
        if (pw) { out->Assign(pw); return true; }
        ++i; off += 12;
    }
    return false;
}
