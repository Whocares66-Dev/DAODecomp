#include "ECBase/ECString.h"

class StringMap {
public:
    int* FindOrDefault(const ECBase::ECString& key);
};

class GdaTables {
public:
    static StringMap s_animIdByName;
    static unsigned char __cdecl LoadAnimNames();
    static int __cdecl GetAnimId(void* name);
};

extern unsigned char g_animNamesLoaded;

// FUNCTION: 0x005CB780
int __cdecl GdaTables::GetAnimId(void* name)
{
    if (g_animNamesLoaded == 0) {
        if (LoadAnimNames() == 0) {
            return 0;
        }
    }
    int id = *s_animIdByName.FindOrDefault(((ECBase::ECString*)name)->ToLowerAscii());
    return id;
}
