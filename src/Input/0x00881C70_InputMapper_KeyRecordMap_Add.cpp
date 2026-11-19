// Candidate for 0x00881C70 InputMapper::KeyRecordMap::Add.

namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace InputMapper {

struct KeyEntry {
    unsigned char a;
    int b;
    std::wstring name;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct KeyRecord {
    unsigned code;
    unsigned char a;
    int b;
    std::wstring name;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

class KeyRecordMap {
public:
    bool Add(unsigned* code, KeyEntry* entry);
    unsigned char* FUN_008819E0(void* out, KeyRecord* rec);
};

}

// FUNCTION: 0x00881C70
bool InputMapper::KeyRecordMap::Add(unsigned* code, KeyEntry* entry)
{
    int out[3];
    KeyRecord rec = { *code, entry->a, entry->b, entry->name, entry->c, entry->d, entry->e };
    unsigned char* r = FUN_008819E0(out, &rec);

    return *(bool*)(r + 8);
}
