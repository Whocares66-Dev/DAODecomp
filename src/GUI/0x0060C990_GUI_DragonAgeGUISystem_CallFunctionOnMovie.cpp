namespace GUI {
struct WStr {
    int unk0;
    int buf;
    int pad[4];
    unsigned int cap;
};

struct GFxVal {
    int type;
    int unk4;
    int data;
    int unkC;
};

class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

class ScaleformManager {
public:
    GuiMovie* FindMovie(void* name);
};

class DragonAgeGUISystem {
public:
    char pad0[0x120];
    ScaleformManager* scaleformManager;
    void CallFunctionOnMovie(void* name, WStr* a, WStr* b);
};
}

__forceinline static int WStrData(GUI::WStr* s)
{
    if (s->cap >= 8) {
        return s->buf;
    }
    return (int)&s->buf;
}

// FUNCTION: 0x0060C990
void GUI::DragonAgeGUISystem::CallFunctionOnMovie(void* name, WStr* a, WStr* b)
{
    GuiMovie* movie = scaleformManager->FindMovie(name);
    if (movie != 0) {
        GFxVal vals[3];
        vals[0].type = 0;
        vals[1].data = WStrData(a);
        vals[1].type = 5;
        vals[2].data = WStrData(b);
        vals[2].type = 5;
        movie->Invoke("MovieUtils.CallFunctionOnMovie", &vals[0], &vals[1], 2);
    }
}
