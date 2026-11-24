#include "ECBase/ECString.h"


namespace GUI {

class GUILogin {
public:
    void AddLanguageEntry(const ECBase::ECString& code, int id);
    void SelectDefaultCountry();
    void FillLanguageList();
};

}

// FUNCTION: 0x0061D750
void GUI::GUILogin::FillLanguageList() {
    {
        AddLanguageEntry("EN", 0x5fece);
    }
    {
        AddLanguageEntry("FR", 0x5fecf);
    }
    {
        AddLanguageEntry("DE", 0x5fed0);
    }
    {
        AddLanguageEntry("IT", 0x5fed1);
    }
    {
        AddLanguageEntry("ES", 0x5fed2);
    }
    {
        AddLanguageEntry("PL", 0x5fed3);
    }
    {
        AddLanguageEntry("RU", 0x5ff00);
    }
    {
        AddLanguageEntry("HU", 0x5ff01);
    }
    {
        AddLanguageEntry("CS", 0x5ff02);
    }
    SelectDefaultCountry();
}
