#include <windows.h>

extern int DAT_00AF046C;

class Resources {
public:
    ~Resources() { Release(); }
    int Size();
    void* Data();
    void Release();
    static Resources Find(void* key, int kind);
    void* handle;
};

namespace Gff4 {
class ImageView {
public:
    void* data;
    unsigned size;
    void* GetRootStructReader(void* out);
};
}

namespace GUI {
class GUIPaperdoll {
public:
    void LoadHeadPresetFile(void* file, bool applyRaceRule);
    void LoadHeadPresetByName(void* key);
};
}

// FUNCTION: 0x0080AB80
void GUI::GUIPaperdoll::LoadHeadPresetByName(void* key)
{
    Resources name = Resources::Find(key, DAT_00AF046C);
    if (name.handle == 0) return;
    {
        unsigned size = name.Size();
        void* data = name.Data();
        Gff4::ImageView view;
        view.data = data;
        view.size = size;
        if (data != 0 && size > 0x1c && *(int*)data == 0x20464647 && ((int*)data)[1] == 0x302e3456) {
            int reader[4];
            view.GetRootStructReader(reader);
            LoadHeadPresetFile(reader, true);
        }
    }
}


