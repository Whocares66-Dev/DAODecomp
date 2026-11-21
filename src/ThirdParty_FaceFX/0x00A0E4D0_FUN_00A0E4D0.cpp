// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero differing bytes; generated EH handler at 0x00AC8608 and funcinfo at 0x00BE3E6C are rejected as name mismatches against blank names. A destructible three-pointer member followed by FxName constructor matches all instructions; pointer types and initialization styles retain identical result. Checker appears to reject compiler-generated references for unnamed addresses.
namespace OC3Ent { namespace Face { struct FxName { int** name; FxName(); }; }}
struct Vector { int* first; int* last; int* end; Vector() : first(0), last(0), end(0) {} ~Vector(); };
struct FUN00A0E4D0 { Vector values; OC3Ent::Face::FxName name; FUN00A0E4D0(); };
// Initializes an empty collection and its name.
// FUNCTION: 0x00A0E4D0
FUN00A0E4D0::FUN00A0E4D0() {}
