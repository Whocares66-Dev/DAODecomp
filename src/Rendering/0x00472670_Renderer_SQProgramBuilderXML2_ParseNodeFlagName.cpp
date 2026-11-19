#include <wchar.h>

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    static unsigned int __stdcall ParseNodeFlagName(unsigned short* text);
};

}

// FUNCTION: 0x00472670
unsigned int __stdcall Renderer::SQProgramBuilderXML2::ParseNodeFlagName(unsigned short* text)
{
    if (_wcsicmp((const wchar_t*)text, L"occluder") == 0) {
        return 1;
    }
    if (_wcsicmp((const wchar_t*)text, L"cutout") == 0) {
        return 2;
    }
    if (_wcsicmp((const wchar_t*)text, L"toolswireframe") == 0) {
        return 4;
    }
    if (_wcsicmp((const wchar_t*)text, L"fadeoutobject") == 0) {
        return 0x10;
    }
    if (_wcsicmp((const wchar_t*)text, L"fadeoutpreemitter") == 0) {
        return 0x80000;
    }
    if (_wcsicmp((const wchar_t*)text, L"LODFade") == 0) {
        return 0x20;
    }
    if (_wcsicmp((const wchar_t*)text, L"transparent") == 0) {
        return 0x40;
    }
    if (_wcsicmp((const wchar_t*)text, L"noDepthTest") == 0) {
        return 0x80;
    }
    if (_wcsicmp((const wchar_t*)text, L"hidden") == 0) {
        return 0x400;
    }
    if (_wcsicmp((const wchar_t*)text, L"sorted_emitter") == 0) {
        return 0x8000;
    }
    if (_wcsicmp((const wchar_t*)text, L"invisiblecaster") == 0) {
        return 0x10000;
    }
    if (_wcsicmp((const wchar_t*)text, L"unsupportedcaster") == 0) {
        return 0x20000;
    }
    return _wcsicmp((const wchar_t*)text, L"ignore_distortion") == 0 ? 0x40000 : 0;
}
