#pragma once

class KDCreatureNode;

class KDCreatureList
{
  public:
    KDCreatureNode *head;
    KDCreatureNode *node;
    unsigned int count;
    static void SplitAtMiddle(KDCreatureList *list, int flag, KDCreatureList *left, KDCreatureList *right);
    static void PartitionAt(KDCreatureList *list, int flag, float split, unsigned int count, KDCreatureList *lo,
                            KDCreatureList *hi);
};
