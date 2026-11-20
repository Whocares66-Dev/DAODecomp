#include <string.h>

struct PathData {
    const char* path;
    int pad[3];
    unsigned flags;
};

struct PathRef {
    PathData* data;
};

// Classifies a path string: marks it absolute (has ':' '/' or '.') or relative, caching in flags.
// FUNCTION: 0x00930D20
bool FUN_00930D20(PathRef* ref)
{
    if (ref->data->flags & 0x4000000)
        return true;
    const char* s = ref->data->path;
    if (strchr(s, ':') || strchr(s, '/') || strchr(s, '.')) {
        ref->data->flags |= 0x4000000;
        return true;
    }
    ref->data->flags |= 0x6000000;
    return false;
}
