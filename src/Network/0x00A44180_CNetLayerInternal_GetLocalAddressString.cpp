namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    static void Format(void* dest, unsigned short* format, ...);
};
}

extern unsigned int g_emptyString;
extern int DAT_00b58e00;

class CNetLayerInternal {
public:
    struct LocalAddressEntry {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        unsigned char b3;
        char pad[12];
    };
    char pad0[0x44];
    int localAddressesFilled;
    int localAddressCount;
    char pad1[0x50 - 0x4c];
    LocalAddressEntry localAddresses[1];
    void* GetLocalAddressString(int kind, unsigned int index);
};

// FUNCTION: 0x00A44180
void* CNetLayerInternal::GetLocalAddressString(int kind, unsigned int index)
{
    if (kind == DAT_00b58e00 && localAddressesFilled != 0 && index < (unsigned int)localAddressCount) {
        unsigned char b0 = localAddresses[index].b0;
        unsigned char b1 = localAddresses[index].b1;
        unsigned char b2 = localAddresses[index].b2;
        unsigned char b3 = localAddresses[index].b3;
        static std::wstring s_text;
        ECBase::ECString::Format(&s_text, (unsigned short*)L"%d.%d.%d.%d", b0, b1, b2, b3);
    }
    return &g_emptyString;
}
