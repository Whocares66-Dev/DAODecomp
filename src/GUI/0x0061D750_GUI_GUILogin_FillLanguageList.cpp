namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* s);
    ~wstring();
};
}

namespace GUI {

class GUILogin {
public:
    void AddLanguageEntry(const std::wstring& code, int id);
    void SelectDefaultCountry();
    void FillLanguageList();
};

}

// FUNCTION: 0x0061D750
void GUI::GUILogin::FillLanguageList() {
    {
        std::wstring en("EN");
        AddLanguageEntry(en, 0x5fece);
    }
    {
        std::wstring fr("FR");
        AddLanguageEntry(fr, 0x5fecf);
    }
    {
        std::wstring de("DE");
        AddLanguageEntry(de, 0x5fed0);
    }
    {
        std::wstring it("IT");
        AddLanguageEntry(it, 0x5fed1);
    }
    {
        std::wstring es("ES");
        AddLanguageEntry(es, 0x5fed2);
    }
    {
        std::wstring pl("PL");
        AddLanguageEntry(pl, 0x5fed3);
    }
    {
        std::wstring ru("RU");
        AddLanguageEntry(ru, 0x5ff00);
    }
    {
        std::wstring hu("HU");
        AddLanguageEntry(hu, 0x5ff01);
    }
    {
        std::wstring cs("CS");
        AddLanguageEntry(cs, 0x5ff02);
    }
    SelectDefaultCountry();
}
