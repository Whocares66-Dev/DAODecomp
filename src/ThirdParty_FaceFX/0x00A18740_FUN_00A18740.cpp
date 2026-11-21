// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero byte differences; compiler-generated EH handler and funcinfo at 0x00AC98F1 and 0x00BE4F7C incorrectly fail name checks because names_agree extracts FUN_00A18740 from their generated symbols and compares it to the metadata address. Placement delete declaration generated the exact EH frame. Checker bug prevents MATCH.
namespace OC3Ent { namespace Face { class FxNamedObject { public: FxNamedObject(const FxNamedObject&); }; class FxBone : public FxNamedObject { public: FxBone(const FxBone&); }; }}
inline void* operator new(unsigned, void* p) { return p; }
void operator delete(void*, void*);
struct Wrapper { unsigned tag; OC3Ent::Face::FxBone bone; };
// Copies a wrapper and its embedded bone into supplied storage.
// FUNCTION: 0x00A18740
void FUN_00A18740(Wrapper* dst, const Wrapper* src) {
    new (dst) Wrapper(*src);
}

