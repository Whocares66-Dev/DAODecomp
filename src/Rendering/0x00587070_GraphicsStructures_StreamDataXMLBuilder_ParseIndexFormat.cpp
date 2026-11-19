#include <wchar.h>

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    int pad0[13];
    int unk34;
    int ParseIndexFormat(const wchar_t* name);
};
}

// FUNCTION: 0x00587070
int GraphicsStructures::StreamDataXMLBuilder::ParseIndexFormat(const wchar_t* name)
{
    if (_wcsicmp(name, L"Index32") == 0) {
        return 1;
    }
    return (_wcsicmp(name, L"Index16") != 0) ? -1 : 0;
}
