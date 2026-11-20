namespace OC3Ent { namespace Face {
class FxObject { public: void FUN_00A0F520(const char*, int, int); };
class FxFaceGraphNode { public: void vfunction4(FxObject*); };
class FxDeltaNode : public FxFaceGraphNode { public: void vfunction4(FxObject*); };
}}
// Calls the base implementation and registers the FxDeltaNode name.
// FUNCTION: 0x00A17A20
void OC3Ent::Face::FxDeltaNode::vfunction4(FxObject* object) {
    FxFaceGraphNode::vfunction4(object);
    object->FUN_00A0F520("FxDeltaNode", 0, 0);
}
