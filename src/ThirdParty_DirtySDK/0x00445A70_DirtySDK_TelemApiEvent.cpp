#include <string.h>
#include "DirtySDK/Net.h"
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

struct TelemRecord {
    unsigned int module;
    unsigned int group;
    unsigned int time;
    unsigned int text[4];
};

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

static __forceinline bool IsAlphaNum(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

#define IS_ALNUM(c) (((c) >= '0' && (c) <= '9') || ((c) >= 'A' && (c) <= 'Z') || ((c) >= 'a' && (c) <= 'z'))
#define IS_VALID_TAG(t) (IS_ALNUM((char)((t) >> 24)) && IS_ALNUM((char)((t) >> 16)) && IS_ALNUM((char)((t) >> 8)) && IS_ALNUM((char)(t)))

// FUNCTION: 0x00445A70
void __cdecl TelemApiEvent(TelemApiRef* ref, int type, int value, const char* text) {
    if (ref != 0 &&
        IS_VALID_TAG((unsigned int)type) &&
        IS_VALID_TAG((unsigned int)value) &&
        TelemApiFilterAllows(ref, (unsigned int)type, (unsigned int)value) == 1) {

        TelemRecord record;
        memset(&record, 0, sizeof(record));

        if (text != 0) {
            char* dst = (char*)record.text;
            for (unsigned int i = 0; i < 15; ++i) {
                char c = *text++;
                if (c == '\0') {
                    break;
                }
                if (!(IS_ALNUM(c) ||
                      c == '.' || c == '/' || c == '+' || c == '-' || c == '=' || c == '_' || c == '~')) {
                    c = '_';
                }
                dst[i] = c;
            }
        }

        record.module = (unsigned int)type;
        record.group = (unsigned int)value;
        record.time = NetTick() / 1000;
        TelemApiRingPush((TelemRing*)ref, &record);
    }
}

}
