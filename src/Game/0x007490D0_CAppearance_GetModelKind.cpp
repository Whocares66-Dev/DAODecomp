namespace std {
struct wstring {
    char raw[0x1c];
    wstring();
    ~wstring();
};
}

struct String {
    std::wstring* ToLowerAscii(void* out);
};

struct CRules {
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};
extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;          // +0x58
    unsigned short originalAppearanceType;  // +0x5A

    unsigned int GetModelKind(unsigned char original);
};

struct WStrSlot {
    int f0, f1, f2, f3, f4, f5, f6;
};

// FUNCTION: 0x007490D0
unsigned int CAppearance::GetModelKind(unsigned char original)
{
    unsigned int type = appearanceType;
    unsigned int kind = 0;
    if (original != 0) {
        type = originalAppearanceType;
    }
    if (type == 0) {
        kind = 1;
    } else {
        std::wstring name;
        if (g_rules->GetString(2, type, 0x5d092182, &name)) {
            String* s = (String*)&name;
            unsigned short c;
            {
                WStrSlot tmp;
                std::wstring* lower = s->ToLowerAscii(&tmp);
                unsigned short* p;
                if (*(unsigned int*)(lower->raw + 0x18) >= 8) {
                    p = *(unsigned short**)(lower->raw + 4);
                } else {
                    p = (unsigned short*)(lower->raw + 4);
                }
                c = *p;
                ((std::wstring*)&tmp)->~wstring();
            }
            switch (c) {
            case 0x73: kind = 1; break;
            case 0x77: kind = 2; break;
            case 0x68: kind = 4; break;
            case 0x70: kind = 8; break;
            }
        }
    }
    return kind;
}
