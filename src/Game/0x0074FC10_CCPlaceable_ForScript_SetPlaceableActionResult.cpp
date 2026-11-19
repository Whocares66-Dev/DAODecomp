class PlaceableStateTable {
public:
    unsigned short GetActionResult(int state, unsigned int action, unsigned int variation);
};

#include <CCPlaceable.h>

// FUNCTION: 0x0074FC10
void CCPlaceable::ForScript_SetPlaceableActionResult(unsigned int param_1, bool param_2, unsigned int param_3)
{
    if (stateTable != 0 && param_2) {
        unsigned short r = stateTable->GetActionResult(state, param_1, param_3);
        if (r != 0xffff) {
            ForScript_SetPlaceableState(r, 0);
        }
    }
    action = 0;
}
