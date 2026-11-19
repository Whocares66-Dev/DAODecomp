#include <windows.h>

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    static bool __stdcall CreateElement(void* document, void* parent, void* name, void** outElement);
};
}

// FUNCTION: 0x005ACDC0
bool __stdcall GraphicsStructures::PHYToXMLBuilder::CreateElement(void* document, void* parent, void* name, void** outElement)
{
    BSTR bstr = SysAllocString((const OLECHAR*)name);
    int (__stdcall* create)(void*, BSTR, void**) = (int (__stdcall*)(void*, BSTR, void**))(*(void***)document)[47];
    name = 0;
    int hr = create(document, bstr, (void**)&name);
    SysFreeString(bstr);
    if (hr < 0) {
        return false;
    }
    if (parent != 0) {
        hr = ((int (__stdcall*)(void*, void*, void*))(*(void***)parent)[21])(parent, name, 0);
    } else {
        hr = ((int (__stdcall*)(void*, void*))(*(void***)document)[46])(document, name);
    }
    if (hr >= 0) {
        *outElement = name;
        return true;
    }
    ((int (__stdcall*)(void*))(*(void***)name)[2])(name);
    return false;
}
