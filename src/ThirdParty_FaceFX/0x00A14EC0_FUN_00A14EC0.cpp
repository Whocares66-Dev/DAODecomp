namespace OC3Ent { namespace Face {
class FxFaceGraphNode {
public:
    virtual ~FxFaceGraphNode();
    int pad04[15];
};
class FxBone;
template<class T> class FxArray {
public:
    T* data;
    unsigned size;
    unsigned capacity;
    ~FxArray();
};
class FxBonePoseNode : public FxFaceGraphNode {
public:
    virtual ~FxBonePoseNode();
    int unk40;
    FxArray<FxBone> unk44;
};
}}
// FUNCTION: 0x00A14EC0 OC3Ent::Face::FxBonePoseNode::~FxBonePoseNode
OC3Ent::Face::FxBonePoseNode::~FxBonePoseNode() {}
