class GuiMovie;

namespace GUI {
class ScaleformManager {
public:
    static void* __stdcall FindMovie(void* name);
    static void __stdcall PlayOutro(void* name);
};
}

class GuiMovie {
public:
    void Invoke(const char* name, int* args, void* values, int count);
    int pad0[0x100 / 4];
    unsigned char unk100;
    bool unk101;
};

struct OutroValue {
    int type;
    int unk4;
    const wchar_t* text;
    int unk0C;
};

// FUNCTION: 0x005119F0
void __stdcall GUI::ScaleformManager::PlayOutro(void* name) {
    GuiMovie* movie = (GuiMovie*)FindMovie(name);
    if (movie != 0) {
        int local_10[4];
        OutroValue local_20;
        local_10[0] = 0;
        local_20.type = 5;
        local_20.text = L"Outro";
        movie->Invoke("_root.PlayScene", local_10, &local_20, 1);
        movie->unk101 = true;
    }
}
