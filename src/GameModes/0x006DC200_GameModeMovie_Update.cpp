#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace ECBase {
template<class T>
class ECDynArray {
public:
    int pad;
    int first;
    int last;
    T* VectorAtOrEmpty(unsigned int index);
    void RemoveAt(unsigned int index);
};
}

class GfxObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool vf20();
};

class GraphicsDevice {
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
    virtual void vf30();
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
    virtual void vf60();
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
    virtual int vfC0();
};

extern GraphicsDevice* g_graphics;

struct Holder {
    int pad;
    std::wstring name;
    __forceinline Holder(const std::wstring& s) : name(s) {}
};

class GameMode {
public:
    void Update(float dt);
};

class GameModeMovie : public GameMode {
public:
    void Update(float dt);
    void Finish();
    bool StartMovie(std::wstring* name);
    char pad0[0x84];
    bool playing;
    char pad1[3];
    ECBase::ECDynArray<std::wstring> queue;
    bool returnToStartMenu;
};

// FUNCTION: 0x006DC200
void GameModeMovie::Update(float dt)
{
    GameMode::Update(dt);
    if (playing) {
        if (g_graphics->vfC0()) {
            GfxObject* obj = (GfxObject*)g_graphics->vfC0();
            if (!obj->vf20()) {
                ECBase::ECDynArray<std::wstring>* arr = &queue;
                int begin = arr->first;
                if (begin != 0 && (arr->last - begin) / 28 != 0) {
                    Holder h(*arr->VectorAtOrEmpty(0));
                    arr->RemoveAt(0);
                    StartMovie(&h.name);
                    return;
                }
            } else {
                return;
            }
        }
    }
    Finish();
}
