#include "Stub.h"
namespace GUI {

class ScaleformManager {
public:
    void PlayOutro(void* name);
};


}
#include "GUI/GUISystem.h"
namespace GUI {


}

// FUNCTION: 0x00523C70
void GUI::GUISystem::PlayOutroByName(void* name)
{
    void* n = name;
    void** vt = *(void***)this;
    int id = ((int (__thiscall*)(GUISystem*, void*))vt[12])(this, n);
    int s = ((int (__thiscall*)(GUISystem*, int))vt[24])(this, id);
    if (s != 0) {
        ScaleformManager* m = scaleformManager;
        if (m != 0) {
            void* p = reinterpret_cast<Stub*>(s + 0x74)->GetAddress_0xC();
            m->PlayOutro(p);
        }
    }
}
