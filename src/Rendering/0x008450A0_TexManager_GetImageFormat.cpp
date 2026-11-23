#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>
#include "ECBase/ECString.h"

extern ECBase::ECString g_imageExtensionDds;
extern ECBase::ECString g_imageExtensionTga;
extern ECBase::ECString g_imageExtensionPng;
extern ECBase::ECString g_imageExtensionJpg;

namespace TexManager {

class TextureManager {
public:
    int GetImageFileType(const ECBase::ECString* wpath);
};

}

#pragma strict_gs_check(on)

// FUNCTION: 0x008450A0
int TexManager::TextureManager::GetImageFileType(const ECBase::ECString* wpath)
{
    const ECBase::ECString* s = wpath;
    int result = 4;
    if ((int)s->size() > 4) {
        ECBase::ECString ext = s->CheckedSubstring(s->size() - 4, 0xffffffff);
        if (ext.operator==(g_imageExtensionDds)) {
            result = 0;
        } else if (ext.operator==(g_imageExtensionTga)) {
            result = 1;
        } else if (ext.operator==(g_imageExtensionPng)) {
            result = 2;
        } else if (ext.operator==(g_imageExtensionJpg)) {
            result = 3;
        }
    }
    return result;
}
