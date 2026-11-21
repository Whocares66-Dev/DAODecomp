// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero bytes differ; checker falsely treats compiler-generated EH handler and funcinfo names containing FUN_00A1AA50 as named references at 0x00AC98F1 and 0x00BE4F7C. Changing capitalization, linkage and declaration attributes did not fix the false positives. A diagnostic invented function name produced MATCH but was discarded because no executable evidence supports that name.
#include <new>
struct Sub { Sub(const Sub&); };
struct Object { int a, b; Sub sub; };
// Copies an object into the supplied storage.
// FUNCTION: 0x00A1AA50
void FUN_00A1AA50(Object* dst, const Object* src) {
    new (dst) Object(*src);
}
