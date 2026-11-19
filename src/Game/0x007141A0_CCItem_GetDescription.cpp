// Candidate for 0x007141A0 CCItem::GetDescription.

namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
};
}

class DescriptionSource {
public:
    void* GetAddress_0xC();
};

class CCItem {
public:
    int pad0[0x51C / 4];
    DescriptionSource description;
    void* GetDescription(void* out);
};

// FUNCTION: 0x007141A0
void* CCItem::GetDescription(void* out)
{
    volatile int tmp = 0;
    unsigned char* src = (unsigned char*)description.GetAddress_0xC();
    unsigned char* dst = (unsigned char*)out;
    dst[0] = src[0];
    int second = *(int*)(src + 4);
    *(int*)(dst + 4) = second;
    ((std::wstring*)(dst + 8))->wstring_copy(src + 8);
    unsigned char b24 = src[0x24];
    dst[0x24] = b24;
    unsigned char b25 = src[0x25];
    dst[0x25] = b25;
    unsigned char b26 = src[0x26];
    dst[0x26] = b26;
    return out;
}
