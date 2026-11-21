#include <windows.h>
#include <msxml.h>

namespace std {
class wstring {
public:
    int pad0[7];
    void resize(unsigned int);
};
}
namespace ECBase {
class ECString {
public:
    std::wstring text;
    int unk1C;
    ECString* Assign(const wchar_t*);
    __forceinline void Set(BSTR value, UINT length) { if (length != 0) Assign(value); else text.resize(0); }
};
}
namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    virtual ~PHYToXMLBuilder();
    virtual void GetXml(ECBase::ECString* outWString);
    IXMLDOMDocument* obj4;
};
}

// FUNCTION: 0x005ACD50
void GraphicsStructures::PHYToXMLBuilder::GetXml(ECBase::ECString* outWString)
{
    IXMLDOMDocument* document = obj4;
    BSTR local;
    int hr = document->get_xml(&local);
    if (hr >= 0) {
        outWString->Set(local, SysStringLen(local));
        SysFreeString(local);
        return;
    }
    outWString->text.resize(0);
}
