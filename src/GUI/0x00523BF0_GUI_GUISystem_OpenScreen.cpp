namespace Core {
    template<class T>
    class Vector {
    public:
        int unk[4];
        bool VectorContains(T* value);
    };
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace GUI {
    class GuiMovie {
    public:
        int pad0[0x100 / 4];
        unsigned char flag100;
    };

    class ScaleformManager {
    public:
        void StopMovie(void* name);
        void RemoveMovie(void* name, bool alsoUnload);
        void OpenMovie(void* key, void* movie, int a, void* b);
        GuiMovie* FindMovie(void* name);
    };

    class GUISystem {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0C();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void vf24();
        virtual void vf28();
        virtual void vf2C();
        virtual int SceneIdByName(void* name);
        virtual void vf34();
        virtual void vf38();
        virtual void vf3C();
        virtual void vf40();
        virtual void vf44();
        virtual void vf48();
        virtual void vf4C();
        virtual void vf50();
        virtual void vf54();
        virtual void vf58();
        virtual void vf5C();
        virtual int Scene(int key);
        virtual void vf64();
        virtual void vf68();
        virtual void vf6C();
        virtual void vf70();
        virtual void vf74();
        virtual void vf78();
        virtual void vf7C();
        virtual void vf80();
        virtual void vf84();
        virtual void vf88();
        virtual void vf8C();
        virtual void vf90();
        virtual void vf94();
        virtual void vf98();
        virtual void vf9C();
        virtual void vfA0();
        virtual void vfA4();
        virtual void vfA8();
        virtual void vfAC();
        virtual void vfB0();
        virtual void vfB4();
        virtual void vfB8();
        virtual void vfBC();
        virtual void vfC0();
        virtual void vfC4();
        virtual void vfC8();
        virtual void vfCC();
        virtual void vfD0();
        virtual void vfD4();
        virtual void vfD8();
        virtual void vfDC();
        virtual void vfE0();
        virtual void vfE4();
        virtual void vfE8();
        virtual void vfEC();
        virtual void vfF0();
        virtual void vfF4();
        virtual void vfF8();
        virtual void vfFC();
        virtual void vf100();
        virtual void vf104();
        virtual void vf108();
        virtual void vf10C();
        virtual void vf110();
        virtual void vf114();
        virtual void vf118();
        virtual void vf11C();
        virtual void vf120();
        virtual void vf124();
        virtual void vf128();
        virtual void vf12C();
        virtual void vf130();
        virtual void vf134();
        virtual void vf138();
        virtual void vf13C();
        virtual void vf140();
        virtual void PlayOutroByName(void* name);
        int pad0[0x68 / 4];
        Core::Vector<unsigned int> cachedSceneIds;
        int pad1[(0x120 - 0x6c - 0x10) / 4];
        ScaleformManager* scaleformManager;
        void OpenScreen(unsigned int name);
    };
}

// FUNCTION: 0x00523BF0
void GUI::GUISystem::OpenScreen(unsigned int name)
{
    int key = SceneIdByName((void*)name);
    int scene = Scene(key);
    if (scene != 0) {
        if (scaleformManager != 0) {
            void* movie = ((Stub*)(scene + 0x74))->GetAddress_0xC();
            scaleformManager->OpenMovie((void*)key, movie, *(int*)(scene + 0x9c), *(void**)(scene + 0xa4));
            GuiMovie* found = scaleformManager->FindMovie(movie);
            if (found != 0) {
                found->flag100 = *(unsigned char*)(scene + 0xbf);
            }
        }
    }
}
