#include "DirtySDK/TelemApi.h"

namespace DirtySDK {

struct TelemFilter {
    int type;
    unsigned int module;
    unsigned int group;
};

struct TelemApiRef {
    char pad0[0x4cc];
    unsigned int numFilters;
    TelemFilter filters[32];
};

// FUNCTION: 0x00444FF0
static int TelemApiFilterAllows(TelemApiRef* ref, unsigned int module, unsigned int group) {
    int allowed = 1;
    for (unsigned int i = 0; i < ref->numFilters; ++i) {
        if ((ref->filters[i].module == 0x2a2a2a2a || ref->filters[i].module == module) &&
            (ref->filters[i].group == 0x2a2a2a2a || ref->filters[i].group == group)) {
            allowed = ref->filters[i].type;
        }
    }
    return allowed == 1;
}

void TelemApiEvent(TelemApiRef* ref, int type, int value, const char* text) {
    if (TelemApiFilterAllows(ref, (unsigned int)type, (unsigned int)value)) {
        ref->numFilters = 0;
    }
}

}
