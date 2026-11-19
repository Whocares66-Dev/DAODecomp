namespace std {
struct wstring;
template<class K, class V> struct map {
    int* find(void* out, void* key);
};
}

extern int DAT_00C1EA84;
void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
extern std::map<std::wstring, int> s_sharedTargets;

class FBEclipseResource {
public:
    static int IsRegistered(void* key);
};
}

// FUNCTION: 0x00457150
int __cdecl Renderer::FBEclipseResource::IsRegistered(void* key)
{
    int iVar1 = DAT_00C1EA84;
    int iter[2];
    int* p = s_sharedTargets.find(iter, key);
    if (*p == 0 || *p != (int)&s_sharedTargets)
    {
        _invalid_parameter_noinfo();
    }
    return p[1] != iVar1;
}
