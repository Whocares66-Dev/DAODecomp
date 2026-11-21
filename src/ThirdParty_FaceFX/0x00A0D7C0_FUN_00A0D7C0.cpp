// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero instruction bytes differ. Placement new FxAnim produces exact EH frame and constructor call. Checker falsely interprets FUN_00A0D7C0 embedded in compiler-generated EH handler and funcinfo symbols as their target address, reporting name mismatches at 0x00AC98F1 and 0x00BE4F7C; 24 repeat checks confirmed the same result.
#include <new>
namespace OC3Ent { namespace Face { class FxAnim { public: FxAnim(); }; } }
// Constructs an animation in the supplied storage.
// FUNCTION: 0x00A0D7C0
void FUN_00A0D7C0(OC3Ent::Face::FxAnim* p) { new (p) OC3Ent::Face::FxAnim; }
