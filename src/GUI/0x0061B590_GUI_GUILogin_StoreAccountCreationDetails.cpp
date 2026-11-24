#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x0061B590 GUI::GUILogin::StoreAccountCreationDetails.



namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class GUIISOEntry;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline const T& ElementAt(unsigned n) const {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    __forceinline const T& operator[](unsigned n) const {
        if (n < size()) return ElementAt(n);
        return s_default;
    }
};
}

class Stub {
public:
    void* GetAddress_0xC();
    bool GetByte_0xC();
};

class EclipseGame;

class OnlineFeatures {
public:
    int pad[0x60 / 4];
    bool b60;
    void CreateAccount(std::wstring w110, std::wstring w138, int i198, int i188, int i1a8,
                       std::wstring wEbp, std::wstring wEdi, bool b220, int zero);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUILogin {
public:
    int pad0[0x110 / 4];
    Stub s110;
    int pad1[(0x138 - 0x114) / 4];
    Stub s138;
    int pad2[(0x188 - 0x13c) / 4];
    SmartData::Attribute i188;
    int pad3[(0x198 - 0x18c) / 4];
    SmartData::Attribute i198;
    int pad4[(0x1a8 - 0x19c) / 4];
    SmartData::Attribute i1a8;
    int pad5[(0x1e0 - 0x1ac) / 4];
    SmartData::Attribute i1e0;
    int pad6[(0x1f0 - 0x1e4) / 4];
    SmartData::Attribute i1f0;
    int pad7[(0x210 - 0x1f4) / 4];
    Stub b210;
    int pad8[(0x220 - 0x214) / 4];
    Stub b220;
    int pad9[(0x2a8 - 0x224) / 4];
    Stub d2a8;
    int pad10[(0x2c4 - 0x2ac) / 4];
    Stub d2c4;
    bool StoreAccountCreationDetails();
};
}

// FUNCTION: 0x0061B590
bool GUI::GUILogin::StoreAccountCreationDetails() {
    if (EclipseGame::Get() != 0) {
    int i1 = i1e0.Get();
    GUIISOEntry* e1 = (*(ECBase::ECDynArray<GUIISOEntry*>*)d2a8.GetAddress_0xC())[i1];
    int i2 = i1f0.Get();
    GUIISOEntry* e2 = (*(ECBase::ECDynArray<GUIISOEntry*>*)d2c4.GetAddress_0xC())[i2];
    bool bl = b210.GetByte_0xC();
    EclipseGame::Get()->GetOnlineFeatures()->b60 = bl;
    EclipseGame::Get()->GetOnlineFeatures()->CreateAccount(
        *(std::wstring*)s110.GetAddress_0xC(),
        *(std::wstring*)s138.GetAddress_0xC(),
        i198.Get(), i188.Get(), i1a8.Get(),
        *(std::wstring*)((Stub*)((char*)e1 + 0x58))->GetAddress_0xC(),
        *(std::wstring*)((Stub*)((char*)e2 + 0x58))->GetAddress_0xC(),
        b220.GetByte_0xC(), 0);
    return true;
    }
    return false;
}
