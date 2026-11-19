unsigned int __cdecl Crc32Wide(void* data, int length);

struct WStr {
    int unk0;
    wchar_t* ptr;
    int pad8[3];
    unsigned int size;
    unsigned int res;
    const wchar_t* c_str() const { return res >= 8 ? ptr : (const wchar_t*)&ptr; }
};

namespace SmartData {
class IAttribute {
public:
    unsigned int GetMemberId(void* name);
};
}

// FUNCTION: 0x00406000
unsigned int SmartData::IAttribute::GetMemberId(void* name)
{
    const WStr& s = *(const WStr*)name;
    unsigned int n = s.size;
    const wchar_t* p = s.c_str();
    return Crc32Wide((void*)p, n);
}
