namespace OC3Ent { namespace Face {
class FxObject { public: FxObject(); virtual ~FxObject(); };
class FxFaceGraphNode;
template<class T> class FxArray {
public:
    T* data;
    unsigned size, capacity;
    FxArray() : data(0), size(0), capacity(0) {}
    ~FxArray();
};
class FxFaceGraph : public FxObject {
public:
    FxArray<FxFaceGraphNode*> unk04;
    int unk10;
    FxArray<FxFaceGraphNode*> unk14;
    FxFaceGraph();
    virtual ~FxFaceGraph();
};
// Initializes the face graph's arrays and counter.
// FUNCTION: 0x00A16150
FxFaceGraph::FxFaceGraph() {
    unk10 = 0;
    try {} catch (...) { throw; }
}
}}
