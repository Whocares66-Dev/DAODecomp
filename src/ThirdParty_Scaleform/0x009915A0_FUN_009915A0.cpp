struct GFxTextFormat;
struct GFxTextParagraphFormat;
struct GFxStyledText {
    bool FUN_0098A530(GFxTextFormat**, GFxTextParagraphFormat**, int);
    void FUN_00985E50(GFxTextParagraphFormat*);
    void FUN_0098C0E0(GFxTextFormat*);
};
struct GFxTextDocView {
    int pad0[4];
    GFxStyledText* document;
    int FUN_00991480(int);
    void FUN_009915A0(int);
};
// Updates the default paragraph and text formats from the character at or before the caret.
// FUNCTION: 0x009915A0
void GFxTextDocView::FUN_009915A0(int key) {
    GFxTextParagraphFormat* value = 0;
    GFxTextFormat* format = 0;
    int pos = FUN_00991480(key);
    if (pos != -1) {
        bool found;
        if (pos == key) {
            GFxStyledText* target = document;
            found = target->FUN_0098A530(&format, &value, key);
        } else {
            GFxStyledText* target = document;
            found = target->FUN_0098A530(&format, &value, key - 1);
        }
        if (found) {
            document->FUN_00985E50(value);
            document->FUN_0098C0E0(format);
        }
    }
}
