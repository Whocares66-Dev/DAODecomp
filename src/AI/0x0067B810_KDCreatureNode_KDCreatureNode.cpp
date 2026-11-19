// Candidate for 0x0067B810 KDCreatureNode::KDCreatureNode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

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

    KDCreatureNode();
    virtual ~KDCreatureNode();
    virtual void vf04();
};

// FUNCTION: 0x0067B810
KDCreatureNode::KDCreatureNode()
{
    flags = 0;
    creature = 0;
    nextByX = 0;
    nextByY = 0;
}
