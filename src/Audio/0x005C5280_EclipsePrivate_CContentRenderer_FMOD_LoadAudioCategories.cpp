#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

extern FMOD::EventSystem* g_fmodEventSystem;

namespace EclipsePrivate {


class CContentRenderer_FMOD : public CContentRenderer {
public:
    bool LoadAudioCategories();
    void* AddCategory(FMOD::EventCategory* category);
private:
    int unk40;
    FMOD::EventProject* unk44;
    std::wstring names[3];
    char unk9C;
};
}

// FUNCTION: 0x005C5280
bool EclipsePrivate::CContentRenderer_FMOD::LoadAudioCategories()
{
    FMOD_RESULT result = g_fmodEventSystem->load("audio_categories.fev", 0, &unk44);
    if (unk44 != 0 && result == FMOD_OK) {
        int count = result;
        if (g_fmodEventSystem->getNumCategories(&count) == FMOD_OK) {
            for (int i = 0; i < count; ++i) {
                FMOD::EventCategory* category;
                if (g_fmodEventSystem->getCategoryByIndex(i, &category) == FMOD_OK) {
                    AddCategory(category);
                }
            }
            return true;
        }
    }
    return false;
}
