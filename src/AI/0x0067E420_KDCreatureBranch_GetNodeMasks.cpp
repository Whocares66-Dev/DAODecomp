// Candidate for 0x0067E420 KDCreatureBranch::GetNodeMasks. Check: python tools/daocheck.py <this file>
#include <string.h>

struct NodeMask8 {
    unsigned int v[8];
};

class IKDNodeQuery {
public:
    virtual ~IKDNodeQuery();
    virtual int vf04();
};

class KDEntrySub {
public:
    char pad0[0x278];
    NodeMask8 mask;
};

class KDEntry {
public:
    char pad0[0x41c];
    KDEntrySub* sub;
};

class KDCreatureNode {
public:
    void GetEntry(unsigned int* out);
};

class KDCreatureBranch {
public:
    char pad0[0x18];
    NodeMask8 roomMask;
    NodeMask8* GetNodeMasks(NodeMask8* out, void* node);
};

// FUNCTION: 0x0067E420
NodeMask8* KDCreatureBranch::GetNodeMasks(NodeMask8* out, void* node) {
    if (((IKDNodeQuery*)node)->vf04() == 1) {
        *out = ((KDCreatureBranch*)node)->roomMask;
        return out;
    }
    unsigned int entryBuf[2];
    ((KDCreatureNode*)node)->GetEntry(entryBuf);
    KDEntry* entry = (KDEntry*)entryBuf[0];
    NodeMask8 tmp;
    memset(&tmp, 0, 32);
    memset(&tmp, 0, 16);
    if (entry->sub != 0) {
        tmp = entry->sub->mask;
    }
    *out = tmp;
    return out;
}
