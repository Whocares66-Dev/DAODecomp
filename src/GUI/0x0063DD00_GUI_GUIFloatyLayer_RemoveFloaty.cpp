#include "Floaty.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class K, class V> struct map {
    int unk0;
    void* find(void* out, void* key);
    unsigned int erase(void* key);
};
}



namespace Core {
class MapBase {
public:
    template<class K, class V> void* MapFindValue(void* key);
};
}

namespace GUI {
class GUIFloatyLayer : public Core::MapBase, public std::map<unsigned int, Floaty*> {
public:
    unsigned int unk4;
    void ReleaseFloaty(void* floatyRef);
    void RemoveFloaty(unsigned int* floatyId);
};
}

// FUNCTION: 0x0063DD00
void GUI::GUIFloatyLayer::RemoveFloaty(unsigned int* floatyId)
{
    unsigned int mv = this->unk4;
    Floaty* local[2];
    int* piVar2 = (int*)this->find(local, &floatyId);
    if (*piVar2 == 0 || *piVar2 != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (piVar2[1] != (int)mv) {
        Floaty** puVar3 = (Floaty**)this->MapFindValue<unsigned int, void*>(&floatyId);
        local[0] = *puVar3;
        if (local[0] != 0) {
            local[0]->Hide();
            ReleaseFloaty(local);
        }
        this->erase(&floatyId);
    }
}
