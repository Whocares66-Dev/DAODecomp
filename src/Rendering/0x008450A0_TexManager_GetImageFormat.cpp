#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>
#pragma push_macro("throw")
// Preserve the legacy out-of-line destructor and its exception-state transitions.
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"
#undef throw

extern std::wstring g_imageExtensionDds;
extern std::wstring g_imageExtensionTga;
extern std::wstring g_imageExtensionPng;
extern std::wstring g_imageExtensionJpg;

namespace TexManager {

class TextureManager {
public:
    int GetImageFileType(void* wpath);
};

}

#pragma inline_depth(0)
#pragma strict_gs_check(on)

// FUNCTION: 0x008450A0
int TexManager::TextureManager::GetImageFileType(void* wpath)
{
    std::wstring* s = (std::wstring*)wpath;
    int result = 4;
    if ((int)s->_Mysize > 4) {
        std::wstring ext = ((const std::wstring*)s)->substr(s->_Mysize - 4, 0xffffffff);
        if (((ECBase::ECString*)&ext)->operator==(*(const ECBase::ECString*)&g_imageExtensionDds)) {
            result = 0;
        } else if (((ECBase::ECString*)&ext)->operator==(*(const ECBase::ECString*)&g_imageExtensionTga)) {
            result = 1;
        } else if (((ECBase::ECString*)&ext)->operator==(*(const ECBase::ECString*)&g_imageExtensionPng)) {
            result = 2;
        } else if (((ECBase::ECString*)&ext)->operator==(*(const ECBase::ECString*)&g_imageExtensionJpg)) {
            result = 3;
        }
    }
    return result;
}
