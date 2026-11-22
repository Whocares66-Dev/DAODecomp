#pragma once

struct KDCreature {
    char pad0[0x120];
    float coordA;
    float coordB;
};

struct KDCreatureNode {
    int unk0;
    KDCreature* creature;
    int unk8;
    KDCreatureNode* next;
    KDCreatureNode* next2;
};

class KDCreatureList {
public:
    KDCreatureNode* head;
    KDCreatureNode* node;
    unsigned int count;
    static void SplitAtMiddle(KDCreatureList* list, int flag, KDCreatureList* left, KDCreatureList* right);
    static void PartitionAt(KDCreatureList* list, int flag, float split, unsigned int count, KDCreatureList* lo, KDCreatureList* hi);
};
