namespace std {
class wstring {
public:
    int pad[3];
    wchar_t buf[8];
    wstring(const wstring& other);
    ~wstring();
};
}

class Resources {
public:
    int unk0;
    Resources(const Resources& other);
    void Release();
    ~Resources() { Release(); }
};

class TlkFile { public: int pad0[2]; std::wstring name; };

class CTlkTable {
public:
    struct TlkEntry {
        TlkFile* file;
        Resources res;
        unsigned char flag;
    };
    struct Vec {
        int proxy;
        volatile int first;
        volatile int last;
        TlkEntry* end;
        __forceinline unsigned Size() { int b = first; if (!b) return 0; int bytes = last - b; return bytes / 12; }
    };
    int pad0[9];
    Vec entries;
    static TlkEntry s_defaultEntry;
    void EraseVectorElementAt(unsigned int index);
    void InsertVectorElementAt(TlkEntry* value, unsigned int index);
    void SetGender(bool female);
};



// FUNCTION: 0x004E5CF0
void CTlkTable::SetGender(bool female)
{
    unsigned int index = 0;
    Vec* v = &entries;
    volatile int offset = 0;
    for (;;) {
        if (index >= v->Size())
            break;
        TlkEntry* e = index < v->Size() ? (TlkEntry*)(v->first + offset) : &s_defaultEntry;
        {
        TlkEntry local = *e;
        std::wstring* text = &local.file->name; std::wstring name(*text);
        if (local.flag != 0) {
            if (female == true) {
                ((CTlkTable*)v)->EraseVectorElementAt(index);
                ((CTlkTable*)v)->InsertVectorElementAt(&local, 0);
            }
        } else if (!female) {
            ((CTlkTable*)v)->EraseVectorElementAt(index);
            ((CTlkTable*)v)->InsertVectorElementAt(&local, 0);
        }

        }
        ++index;
        offset += 12;
    }
}




