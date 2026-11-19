// Candidate for 0x00A328A0 NameRegistry::~NameRegistry

namespace ECMemory {
void __cdecl Free(void* p);
}

void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (__thiscall* dtor)(void*));

namespace std {
class wstring {
public:
    int buf[7];
    ~wstring();
};

template<class T> class vector {
public:
    int buf[4];
    ~vector();
};

template<> class vector<void*> {
public:
    int buf[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class NameRegistry {
public:
    class Bucket {
    public:
        int pad0[24];
        ~Bucket();
    };

    struct Block {
        Bucket items[0x1000];
        Block* next;
        ~Block() {}
    };

    ~NameRegistry();
    void FreeTables();

private:
    int pad0[4];
    Block* blocks;              // +0x10
    int pad1[10];
    std::wstring names0[0x80];  // +0x3c
    int pad6[2];
    std::vector<void*> v0;      // +0xe44
    std::vector<void*> v1;      // +0xe54
    std::vector<void*> v2;      // +0xe64
    std::vector<void*> v3;      // +0xe74
    std::vector<void*> v4;      // +0xe84
    std::vector<void*> v5;      // +0xe94
    int pad2[2];
    std::vector<void*> v6;      // +0xeac
    std::vector<std::wstring> vs7;  // +0xebc
    std::vector<std::wstring> vs8;  // +0xecc
    std::vector<void*> v7;      // +0xedc
    std::vector<void*> v8;      // +0xeec
    std::vector<void*> v9;      // +0xefc
    std::vector<void*> v10;     // +0xf0c
    std::vector<void*> v11;     // +0xf1c
    std::vector<std::wstring> vs9;  // +0xf2c
    int pad3[8];
    std::wstring w0, w1, w2, w3, w4;  // +0xf5c .. +0xfe8
    int pad4[2];
    void* ptrFF0;               // +0xff0
    void* ptrFF4;               // +0xff4
    int pad7[(0x148c - 0xff8) / 4];
    std::wstring w14;           // +0x148c
    int pad8[16];
    std::wstring w15;           // +0x14e8
    int pad9[11];
    std::wstring w16;           // +0x1530
    int pad10[1];
    std::wstring w17;           // +0x1550
    int pad11[(0x9dc8 - 0x156c) / 4];
    void* ptr9dc8;
    int pad5[(0x9dfc - 0x9dcc) / 4];
    std::wstring arr18[0x20];   // +0x9dfc
    int pad12[1];
    std::wstring w19;
    std::vector<std::wstring> vs1a;
};

// FUNCTION: 0x00A328A0
NameRegistry::~NameRegistry() {
    FreeTables();
    if (ptrFF4 != 0) {
        ECMemory::Free(ptrFF4);
        ptrFF4 = 0;
    }
    if (ptrFF0 != 0) {
        ECMemory::Free(ptrFF0);
        ptrFF0 = 0;
    }
    if (ptr9dc8 != 0) {
        ECMemory::Free(ptr9dc8);
        ptr9dc8 = 0;
    }
    Block* p = blocks;
    while (p != 0) {
        Block* cur = p;
        p = cur->next;
        cur->~Block();
        ECMemory::Free(cur);
    }
}
