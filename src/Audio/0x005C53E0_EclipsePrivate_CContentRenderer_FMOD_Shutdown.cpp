// Candidate for 0x005C53E0 EclipsePrivate::CContentRenderer_FMOD::Shutdown. Check: python tools/daocheck.py <this file>

void __cdecl ReleaseAudioCategoryTable();
extern int* g_fmodEventSystem;

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    void Shutdown();
private:
    int pad0[0x11];
    void* field44;
};
}

// FUNCTION: 0x005C53E0
void EclipsePrivate::CContentRenderer_FMOD::Shutdown()
{
    ReleaseAudioCategoryTable();
    if (g_fmodEventSystem != 0) {
        void* obj = field44;
        if (obj != 0) {
            typedef void (__stdcall *Fn)(void*);
            Fn fn = (Fn)(**(void***)obj);
            fn(obj);
            field44 = 0;
        }
        typedef void (__stdcall *Fn2)(int*);
        Fn2 fn2 = (Fn2)((*(void***)g_fmodEventSystem)[1]);
        fn2(g_fmodEventSystem);
        g_fmodEventSystem = 0;
    }
}
