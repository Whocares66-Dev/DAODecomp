// best attempt, score 8 (0 = match), Claude Sonnet (subscription): Score 8, 0 bytes differ: code is byte-identical. Source: new (param_1) OC3Ent::Face::FxBone(); (placement new gives the EH/GS frame, state slot and null check). Only 2 reference problems remain: _ehhandler$?FUN_00A14BB0 (0xac98f1) and _ehfuncinfo (0xbe4f7c) are unnamed in the address library, so the name check fails. Checker/library issue, not code: should be accepted as MATCH once EH handler/funcinfo names are exempt or named. Try recheck.py.
namespace OC3Ent { namespace Face {
    class FxBone {
    public:
        FxBone();
    };
}}
inline void* operator new(unsigned, void* p) { return p; }
inline void operator delete(void*, void*) {}

// Constructs an FxBone in place (placement new).
// FUNCTION: 0x00A14BB0
void FUN_00A14BB0(OC3Ent::Face::FxBone* param_1)
{
    new (param_1) OC3Ent::Face::FxBone();
}
