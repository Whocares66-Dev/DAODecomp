namespace std {
class wstring {
public:
    int unk0;
    wchar_t* bufPtr;   // +4: heap buffer, or inline data when capacity < 8
    char pad8[0x10];
    unsigned int capacity;    // +0x18
};
}

extern "C" size_t __cdecl wcslen(const wchar_t* s);
#pragma intrinsic(wcslen)

namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};

class File {
public:
    void* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
};

class Block {
public:
    File* file;               // +0
    unsigned int typeWord;    // +4
    void* data;               // +8
    unsigned int size;        // +0xC
    void* buffer;             // +0x10
    void* children;           // +0x14
    void FUN_004DC530(unsigned int field, void* block);
    void SetString(unsigned int field, std::wstring* text);
};
}

// FUNCTION: 0x00478A40
void Gff4::Block::SetString(unsigned int field, std::wstring* text)
{
    wchar_t* data;
    if (text->capacity >= 8) {
        data = text->bufPtr;
    } else {
        data = (wchar_t*)&text->bufPtr;
    }
    Gff4::File* file = this->file;
    unsigned int count = wcslen(data) + 1;
    void* pvVar3 = file->NewBlockFwd(Gff4::TypeWord(0xe), count, data);
    this->FUN_004DC530(field, pvVar3);
}
