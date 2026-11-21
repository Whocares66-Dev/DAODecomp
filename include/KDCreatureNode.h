#pragma once

class IKDNode {
public:
    virtual ~IKDNode();
    virtual void vf04();
};

class KDCreatureNode : public IKDNode {
public:
    virtual ~KDCreatureNode();  // slot 0, 0x0067B830
    virtual void vf04();  /* override slot 1, not yet matched */
    static void LinkSorted(void* nodes, unsigned int count, int axis);
    void SetCreature(void* creature, int unused);
    void GetEntry(unsigned int* out);
    KDCreatureNode();
    union { void* creature; unsigned int unk4; };
    union { unsigned int flags; unsigned int unk8; };
    KDCreatureNode* nextByX;  // +0xC own, 3 files; also: KDCreatureNode* next (used, 1 files)
    KDCreatureNode* nextByY;  // +0x10 own, 3 files; also: KDCreatureNode* next2 (used, 1 files)
};

