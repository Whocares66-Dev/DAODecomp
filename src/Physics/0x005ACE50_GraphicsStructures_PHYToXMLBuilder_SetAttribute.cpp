#include <windows.h>

namespace GraphicsStructures {
struct PHYVariant {
    unsigned short vt;
    unsigned short r1;
    unsigned short r2;
    unsigned short r3;
    BSTR bstrVal;
    unsigned int pad;
};

class PHYToXMLBuilder {
public:
    static bool __stdcall SetAttribute(void* element, void* name, void* value);
};
}

typedef int (__stdcall *PHYSetAttrFn)(void* self, BSTR name, GraphicsStructures::PHYVariant value);

// FUNCTION: 0x005ACE50
bool __stdcall GraphicsStructures::PHYToXMLBuilder::SetAttribute(void* element, void* name, void* value)
{
    BSTR bstrValue = SysAllocString((const OLECHAR*)value);
    BSTR bstrName = SysAllocString((const OLECHAR*)name);
    PHYVariant v;
    v.vt = 8;
    v.bstrVal = bstrValue;
    int hr = ((PHYSetAttrFn)(*(void***)element)[45])(element, bstrName, v);
    SysFreeString(bstrName);
    SysFreeString(bstrValue);
    return hr >= 0;
}
