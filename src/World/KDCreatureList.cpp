#include "KDCreatureList.h"
#include "KDCreatureNode.h"

// From src/World/0x0067B580_KDCreatureList_PartitionAt.cpp
// FUNCTION: 0x0067B580
void KDCreatureList::PartitionAt(KDCreatureList *list, int flag, float split, unsigned int count, KDCreatureList *lo,
                                 KDCreatureList *hi)
{
    hi->head = hi->node = 0;
    lo->head = lo->node = 0;
    lo->count = hi->count = 0;
    KDCreatureNode *n = list->head;
    if (flag == 0)
    {
        while (n != 0 && lo->count < count)
        {
            if (static_cast<KDCreature *>(n->creature)->coordA <= split)
            {
                if (lo->head != 0)
                {
                    lo->node->next2 = n;
                }
                else
                {
                    lo->head = n;
                }
                lo->count++;
                lo->node = n;
            }
            else
            {
                if (hi->head != 0)
                {
                    hi->node->next2 = n;
                }
                else
                {
                    hi->head = n;
                }
                hi->count++;
                hi->node = n;
            }
            n = n->next2;
        }
        if (hi->count + lo->count < list->count && n != 0)
        {
            if (hi->head != 0)
            {
                hi->node->next2 = n;
            }
            else
            {
                hi->head = n;
            }
            hi->node = list->node;
            hi->count = list->count - lo->count;
        }
        lo->node->next2 = 0;
        hi->node->next2 = 0;
    }
    else
    {
        while (n != 0 && lo->count < count)
        {
            if (static_cast<KDCreature *>(n->creature)->coordB <= split)
            {
                if (lo->head != 0)
                {
                    lo->node->next = n;
                }
                else
                {
                    lo->head = n;
                }
                lo->count++;
                lo->node = n;
            }
            else
            {
                if (hi->head != 0)
                {
                    hi->node->next = n;
                }
                else
                {
                    hi->head = n;
                }
                hi->count++;
                hi->node = n;
            }
            n = n->next;
        }
        if (hi->count + lo->count < list->count && n != 0)
        {
            if (hi->head != 0)
            {
                hi->node->next = n;
            }
            else
            {
                hi->head = n;
            }
            hi->node = list->node;
            hi->count = list->count - lo->count;
        }
        lo->node->next = 0;
        hi->node->next = 0;
    }
}

// From src/World/0x0067B6F0_KDCreatureList_SplitAtMiddle.cpp
// FUNCTION: 0x0067B6F0
void KDCreatureList::SplitAtMiddle(KDCreatureList *list, int flag, KDCreatureList *left, KDCreatureList *right)
{
    left->count = right->count = 0;
    if (list->count > 1)
    {
        KDCreatureNode *head = list->head;
        KDCreatureNode *tail = list->node;
        float *pa = &static_cast<KDCreature *>(head->creature)->coordA;
        if (flag == 0)
        {
            float mid = (float)((static_cast<KDCreature *>(tail->creature)->coordA - *pa) * 0.5 + *pa);
            left->node = head;
            left->head = head;
            right->node = tail;
            right->head = tail;
            right->count = 1;
            left->count = 1;
            KDCreatureNode *n = head->next;
            while (n != 0 && static_cast<KDCreature *>(n->creature)->coordA < mid)
            {
                left->count++;
                left->node = n;
                n = n->next;
            }
            right->head = n;
            right->count = list->count - left->count;
            left->node->next = 0;
        }
        else
        {
            float mid = (float)((static_cast<KDCreature *>(tail->creature)->coordB - pa[1]) * 0.5 + pa[1]);
            left->node = head;
            left->head = head;
            right->node = tail;
            right->head = tail;
            right->count = 1;
            left->count = 1;
            KDCreatureNode *n = head->next2;
            while (n != 0 && static_cast<KDCreature *>(n->creature)->coordB < mid)
            {
                left->count++;
                left->node = n;
                n = n->next2;
            }
            right->head = n;
            right->count = list->count - left->count;
            left->node->next2 = 0;
        }
    }
}
