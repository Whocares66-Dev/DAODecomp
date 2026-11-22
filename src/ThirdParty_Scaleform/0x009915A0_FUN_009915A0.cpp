#include "GFxStyledText.h"
// The document-view header has independent helper declarations.
#define GRefCountBaseImpl DocViewRefCountBaseImpl
#define GRefCountBase DocViewRefCountBase
#define Ref DocViewRef
#include "GFxTextDocView.h"
#undef Ref
#undef GRefCountBase
#undef GRefCountBaseImpl

// Methods absent from the consolidated headers; no additional object state.
struct StyledTextMethods : GFxStyledText {
    bool FUN_0098A530(GFxTextFormat**, GFxTextParagraphFormat**, int);
    void FUN_00985E50(GFxTextParagraphFormat*);
    void FUN_0098C0E0(GFxTextFormat*);
};
struct DocViewMethods : GFxTextDocView {
    int FUN_00991480(int);
    void FUN_009915A0(int);
};
// Updates the default paragraph and text formats from the character at or before the caret.
// FUNCTION: 0x009915A0
void DocViewMethods::FUN_009915A0(int key) {
    GFxTextParagraphFormat* value = 0;
    GFxTextFormat* format = 0;
    int pos = FUN_00991480(key);
    if (pos != -1) {
        bool found;
        if (pos == key) {
            StyledTextMethods* target = reinterpret_cast<StyledTextMethods*>(p10.p);
            found = target->FUN_0098A530(&format, &value, key);
        } else {
            StyledTextMethods* target = reinterpret_cast<StyledTextMethods*>(p10.p);
            found = target->FUN_0098A530(&format, &value, key - 1);
        }
        if (found) {
            reinterpret_cast<StyledTextMethods*>(p10.p)->FUN_00985E50(value);
            reinterpret_cast<StyledTextMethods*>(p10.p)->FUN_0098C0E0(format);
        }
    }
}
