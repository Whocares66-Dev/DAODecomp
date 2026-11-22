namespace std {
struct wstring {
    int pad0;
    wchar_t buf[8];
    unsigned int size;
    unsigned int res;
    wstring(const char* s);
    ~wstring();
    wstring& operator=(const wstring& o);
};
}

namespace ECBase {
struct ECString : std::wstring {
    ECString(const char* s) : std::wstring(s) {}
    std::wstring Trim(const wchar_t* chars);
};
}

class String {
public:
    long WideToLongSigned();
};

class TiXmlElement {
public:
    const char* Attribute(const char* name);
};

class AddInItem {
public:
    int pad0[0x38 / 4];
    std::wstring w38;
    std::wstring w54;
    int pad70[(0x134 - 0x70) / 4];
    int unk134;
    int unk138;
    int unk13C;
    unsigned char unk140;
    unsigned char unk141;
    static wchar_t* s_trimChars;
    void ParseXml(TiXmlElement* element);
    bool ParseOfferFields(void* element);
    bool IsComplete();
};

// FUNCTION: 0x004A1080
void AddInItem::ParseXml(TiXmlElement* element)
{
    if (element) {
        w38 = ((ECBase::ECString*)&std::wstring(element->Attribute("UID")))->Trim(s_trimChars);
        w54 = ((ECBase::ECString*)&std::wstring(element->Attribute("ExtendedModuleUID")))->Trim(s_trimChars);

        if (w54.size == 0) {
            w54 = ((ECBase::ECString*)&std::wstring(element->Attribute("ExtendedModuleName")))->Trim(s_trimChars);
            if (w54.size == 0) {
                w54 = ECBase::ECString("single player");
            }
        }

        std::wstring pr(element->Attribute("Priority"));
        if (pr.size != 0) {
            unk13C = ((String*)&pr)->WideToLongSigned();
        }
        pr = ECBase::ECString(element->Attribute("Presentation"));
        if (pr.size != 0) {
            unk134 = ((String*)&pr)->WideToLongSigned();
        }
        pr = ECBase::ECString(element->Attribute("BioWare"));
        if (pr.size != 0) {
            unk141 = ((String*)&pr)->WideToLongSigned() != 0;
        }
    }
    ParseOfferFields(element);
    IsComplete();
}
