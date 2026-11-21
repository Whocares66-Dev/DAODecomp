namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class LocString {
public:
    int unk0;
    int unk1;
    std::wstring text;
    int unk24;
    LocString(unsigned int stringId);
    void* GetText();
};

void* operator_new(unsigned int size);
class GUIISOEntry {
public:
    int pad[0xa8 / 4];
    GUIISOEntry(void* isoCode, void* text);
    static void* operator new(unsigned int n) { return operator_new(n); }
    static void operator delete(void* p);
};

namespace std { template<class T> class vector { public: void push_back(const T& value); }; }

class Stub {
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
    std::vector<GUIISOEntry*>* GetAddress_0xC();
};

void* operator_new(unsigned int size);

__forceinline void AddEntry(Stub& list, GUIISOEntry* entry) { std::vector<GUIISOEntry*>* v = list.GetAddress_0xC(); v->push_back(entry); }

namespace GUI {

class GUILogin {
public:
    int pad0[0x2c4 / 4];
    Stub list2c4;
    void AddLanguageEntry(unsigned int isoCode, unsigned int stringRef);
};

}

// FUNCTION: 0x0061C680
void GUI::GUILogin::AddLanguageEntry(unsigned int isoCode, unsigned int stringRef) {
    LocString text(stringRef);
    GUIISOEntry* entry = new GUIISOEntry((void*)isoCode, text.GetText());
    AddEntry(list2c4, entry);
    list2c4.unk9();
}
