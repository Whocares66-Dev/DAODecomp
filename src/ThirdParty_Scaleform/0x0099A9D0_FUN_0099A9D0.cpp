#include "GFxTextEditorKit.h"

struct Holder { void FUN_00994170(unsigned, unsigned); };

// Adds the local operation without changing the verified base layout.
struct GFxTextEditorKitSelection : GFxTextEditorKit {
    void FUN_0099A9D0(unsigned, unsigned);
};

// Conditionally updates the cursor, then forwards the selection range to the contained object.
// FUNCTION: 0x0099A9D0
void GFxTextEditorKitSelection::FUN_0099A9D0(unsigned first, unsigned second) {
    if (!Flag0() || Flag1()) FUN_00999880(second, SelectionFlag());
    reinterpret_cast<Holder*>(unk10.p)->FUN_00994170(first, second);
}
