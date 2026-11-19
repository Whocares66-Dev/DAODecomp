// Candidate for 0x0067A270 KDCreatureNode::LinkSorted.

class IKDNode {
public:
    virtual ~IKDNode();
    virtual void vf04();
};

class KDCreatureNode : public IKDNode {
public:
    void* creature;
    unsigned int flags;
    KDCreatureNode* nextByX;
    KDCreatureNode* nextByY;

    static void LinkSorted(void* nodes, unsigned int count, int axis);
};

// FUNCTION: 0x0067A270
void KDCreatureNode::LinkSorted(void* nodes, unsigned int count, int axis)
{
    unsigned int n = count - 1;
    unsigned int i = 0;
    if (axis == 0) {
        if (n > 0) {
            do {
                KDCreatureNode* a = ((KDCreatureNode**)nodes)[i];
                KDCreatureNode* b = ((KDCreatureNode**)nodes)[i + 1];
                a->nextByY = b;
                i = i + 1;
            } while (i < n);
        }
    }
    else if (n > 0) {
        do {
            KDCreatureNode* a = ((KDCreatureNode**)nodes)[i];
            KDCreatureNode* b = ((KDCreatureNode**)nodes)[i + 1];
            a->nextByX = b;
            i = i + 1;
        } while (i < n);
    }
}
