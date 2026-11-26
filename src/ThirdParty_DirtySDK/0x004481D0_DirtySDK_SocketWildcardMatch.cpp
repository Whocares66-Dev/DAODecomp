#include <string.h>
#include "DirtySDK/Socket.h"

namespace DirtySDK {

struct SocketNameMapEntry {
    char dnsName[0x6c];
};

struct SocketState {
    char pad00[0x288];
    SocketNameMapEntry nameMap[32];
};

// FUNCTION: 0x004481D0
static int SocketWildcardMatch(const char* pattern, const char* name) {
    if (*pattern == '\0') {
        return 0;
    }
    const char* patEnd = pattern + strlen(pattern) - 1;
    if (*pattern == '*') {
        const char* nameEnd = name + strlen(name) - 1;
        while (nameEnd != name && patEnd != pattern && *nameEnd == *patEnd) {
            nameEnd--;
            patEnd--;
        }
        if (*patEnd == '*') {
            nameEnd++;
            patEnd++;
        }
        return strcmp(nameEnd, patEnd) == 0;
    }
    if (*patEnd == '*') {
        const char* p = pattern;
        const char* n = name;
        while (*n != '\0' && *p != '\0' && *n == *p) {
            n++;
            p++;
        }
        return *p == '*';
    }
    return strcmp(name, pattern) == 0;
}

static SocketNameMapEntry* SocketFindNameMapEntry(SocketState* state, const char* name) {
    unsigned int i;
    SocketNameMapEntry* found;
    for (i = 0, found = 0; i < 32; ++i) {
        if (SocketWildcardMatch(state->nameMap[i].dnsName, name)) {
            found = &state->nameMap[i];
            break;
        }
    }
    return found;
}

int SocketControl(SocketRec* sock, int selector, int value, void* buffer, void* extra) {
    return SocketFindNameMapEntry((SocketState*)buffer, (const char*)extra) != 0;
}

}
