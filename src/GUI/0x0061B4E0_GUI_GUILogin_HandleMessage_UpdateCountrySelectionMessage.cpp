extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

struct DynRange {
    int unk0;
    int begin;
    int end;
};

class AttrString { public: std::wstring& Get(); };

class GUIISOEntry {
public:
    int pad0[0x58 / 4];
    AttrString name;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* begin;
    T* end;
    unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
    __forceinline const T& ElementAt(unsigned n) const {
        if (!(n < size())) _invalid_parameter_noinfo();
        return begin[n];
    }
    __forceinline const T& operator[](unsigned n) const {
        if (n < size()) return ElementAt(n);
        return s_default;
    }
};
}

class AttrDyn { public: const ECBase::ECDynArray<GUIISOEntry*>& Get(); };

class OnlineFeatures {
public:
    int pad0[0x6c20 / 4];
    std::wstring field6c20;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace SmartData {
class Attribute {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetSelection(int v);
    int Get();
};
}

class ActiveWidget {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetValue(int v);
};

struct GUIMessage {
    int unk0;
    int index;
};

namespace GUI {
class GUILogin {
public:
    int pad0[0x1e0 / 4];
    SmartData::Attribute choice1e0;
    int pad1[(0x258 - 0x1e4) / 4];
    ActiveWidget widget258;
    int pad2[(0x268 - 0x25c) / 4];
    ActiveWidget widget268;
    int pad3[(0x2a8 - 0x26c) / 4];
    AttrDyn d2a8;
    bool HandleMessage_UpdateCountrySelectionMessage(void* message);
};
}

// FUNCTION: 0x0061B4E0
bool GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage(void* message) {
    int index = ((GUIMessage*)message)->index;
    if (choice1e0.Get() != index) {
        choice1e0.SetSelection(index);
        const std::wstring& ws = d2a8.Get()[choice1e0.Get()]->name.Get();
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* features = game->GetOnlineFeatures();
        features->field6c20 = ws;
        widget258.SetValue(0);
        widget268.SetValue(0);
    }
    return true;
}
