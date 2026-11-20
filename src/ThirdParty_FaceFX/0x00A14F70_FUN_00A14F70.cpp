namespace OC3Ent { namespace Face {
template<class T> class FxArray { public: T* data; unsigned size, capacity; FxArray() : data(0), size(0), capacity(0) {} ~FxArray(); };
class FxBone;
class FxFaceGraphNode { public: FxFaceGraphNode(); virtual ~FxFaceGraphNode(); char pad04[0x30]; unsigned char unk34; char pad35[0x0b]; };
class FxBonePoseNode : public FxFaceGraphNode { public: FxBonePoseNode(); int unk40; FxArray<FxBone> unk44; };
// Initializes the node and clears its pose data.
// FUNCTION: 0x00A14F70 OC3Ent::Face::FxBonePoseNode::FxBonePoseNode
FxBonePoseNode::FxBonePoseNode() { unk34 = 0; try {} catch (...) { throw; } }
}}

