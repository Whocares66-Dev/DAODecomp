namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const char* s);
};
}

class CAppearance {
public:
    static void __stdcall EquipmentPartName(std::wstring* out, unsigned char part);
};

// FUNCTION: 0x00748120
void __stdcall CAppearance::EquipmentPartName(std::wstring* out, unsigned char part)
{
    static std::wstring s_equipmentPartNames[7];
    if (part < 7) {
        *out = s_equipmentPartNames[part];
        return;
    }
    reinterpret_cast<ECBase::ECString*>(out)->Assign("");
}
