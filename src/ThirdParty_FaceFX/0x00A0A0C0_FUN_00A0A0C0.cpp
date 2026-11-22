// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): COMPILER: placement new matches all 74 bytes, but checker rejects compiler-generated EH handler at 0x00AC98F1 and funcinfo at 0x00BE4F7C because address-library names are empty; these generated symbols cannot be renamed in C++.
#include <new>
namespace OC3Ent { namespace Face { class FxAnimGroup { public: FxAnimGroup(); }; } }
// Constructs an animation group at the supplied address.
// FUNCTION: 0x00A0A0C0
void FUN_00A0A0C0(OC3Ent::Face::FxAnimGroup* p) { new (p) OC3Ent::Face::FxAnimGroup; }
