#include <windows.h>
#include "Resources.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)

extern int DAT_00AF046C;

inline Resources::~Resources() { Release(); }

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
    if (name.resource == 0) return;
    {
        unsigned size = name.Size();
        void* data = name.Data();
        unsigned viewStorage[2];
        Gff4::ImageView& view = *reinterpret_cast<Gff4::ImageView*>(viewStorage);
        view.unk0 = (unsigned int)data;
        view.unk4 = size;
        if (data != 0 && size > 0x1c && *(int*)data == 0x20464647 && ((int*)data)[1] == 0x302e3456) {
            int reader[4];
            view.GetRootStructReader(reader);
            LoadHeadPresetFile(reader, true);
        }
    }
}


