// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero instruction bytes differ; checker incorrectly flags generated EH handler at 0x00AC98F1 and funcinfo at 0x00BE4F7C because names_agree interprets FUN_00A17300 embedded in compiler-generated symbol names as their own address. Placement new Object matches all instructions; parameter types, casts, local pointer variants and value initialization did not remove metadata errors. Checker needs to exempt generated EH symbols from FUN address matching.
#include <new>
namespace OC3Ent { namespace Face {
struct FxName { int** name; FxName(); };
}}
struct Object { int unk0; OC3Ent::Face::FxName name; };
// Constructs the name member of an object when its storage is non-null.
// FUNCTION: 0x00A17300
void FUN_00A17300(void* p) {
    new (p) Object;
}
