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
    static void PartitionAt(KDCreatureList* list, int flag, float split, int count, KDCreatureList* lo, KDCreatureList* hi);
};

// FUNCTION: 0x0067B6F0
void KDCreatureList::SplitAtMiddle(KDCreatureList* list, int flag, KDCreatureList* left, KDCreatureList* right)
{
    left->count = right->count = 0;
    if (list->count > 1) {
        KDCreatureNode* head = list->head;
        KDCreatureNode* tail = list->node;
        float* pa = &head->creature->coordA;
        if (flag == 0) {
            float mid = (float)((tail->creature->coordA - *pa) * 0.5 + *pa);
            left->node = head;
            left->head = head;
            right->node = tail;
            right->head = tail;
            right->count = 1;
            left->count = 1;
            KDCreatureNode* n = head->next;
            while (n != 0 && n->creature->coordA < mid) {
                left->count++;
                left->node = n;
                n = n->next;
            }
            right->head = n;
            right->count = list->count - left->count;
            left->node->next = 0;
        } else {
            float mid = (float)((tail->creature->coordB - pa[1]) * 0.5 + pa[1]);
            left->node = head;
            left->head = head;
            right->node = tail;
            right->head = tail;
            right->count = 1;
            left->count = 1;
            KDCreatureNode* n = head->next2;
            while (n != 0 && n->creature->coordB < mid) {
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
