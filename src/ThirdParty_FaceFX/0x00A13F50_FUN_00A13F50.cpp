// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00AC98F1 and 0x00BE4F7C empty library names cannot be right because these are compiler-generated EH handler and function-info references. Placement new produces 0 differing bytes; checker flags both unnamed references as names differ.
#include <new>
namespace OC3Ent { namespace Face { class FxFaceGraphNodeUserProperty { public: FxFaceGraphNodeUserProperty(int); }; }}
// Initializes a user property when the pointer is non-null.
// FUNCTION: 0x00A13F50
void FUN_00A13F50(OC3Ent::Face::FxFaceGraphNodeUserProperty* property) { new (property) OC3Ent::Face::FxFaceGraphNodeUserProperty(0); }
