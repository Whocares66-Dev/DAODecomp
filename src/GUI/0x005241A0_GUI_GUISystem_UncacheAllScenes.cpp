extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace Core {
template<class T> class Vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned Size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* At(unsigned i) {
        if (first != 0) {
            if (i < Size()) {
                return &(*this)[i];
            }
        }
        return &ECBase::ECDynArray<T>::s_default;
    }
    void VectorClear(char clear);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace GUI {
class ScaleformManager {
public:
    bool HasMovie(void* name);
    void RemoveMovie(void* name, bool alsoUnload);
};

class GUIScene {
public:
    int pad0[0x74 / 4];
    Stub movieName;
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
    virtual GUIScene* Scene(int key);
    int pad0[0x6c / 4 - 1];
    Core::Vector<int> cachedSceneIds;
    int pad1[(0x120 - 0x6c - 0x10) / 4];
    ScaleformManager* scaleformManager;
    void UncacheAllScenes();
};
}

// FUNCTION: 0x005241A0
void GUI::GUISystem::UncacheAllScenes()
{
    for (unsigned i = 0; i < cachedSceneIds.Size(); ++i) {
        GUIScene* scene = Scene(*cachedSceneIds.At(i));
        if (scene != 0) {
            ScaleformManager* sm = scaleformManager;
            if (sm != 0) {
                void* name = scene->movieName.GetAddress_0xC();
                if (!sm->HasMovie(name))
                    scaleformManager->RemoveMovie(name, true);
            }
        }
    }
    cachedSceneIds.VectorClear(0);
}
