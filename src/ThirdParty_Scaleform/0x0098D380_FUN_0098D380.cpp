class GFxTextFormat;
class GFxTextParagraphFormat;

// The destructor at 0x0098D3A0 identifies this object as GFxStyledText.
class GFxStyledText {
public:
    unsigned FUN_0098C950(const wchar_t*, unsigned, int, GFxTextFormat*, GFxTextParagraphFormat*);
    void FUN_0098D380(const wchar_t*, unsigned, GFxTextFormat*, GFxTextParagraphFormat*);
};

// Forwards wide text and formatting to the general text routine with mode 1.
// FUNCTION: 0x0098D380
void GFxStyledText::FUN_0098D380(const wchar_t* text, unsigned length,
    GFxTextFormat* format, GFxTextParagraphFormat* paragraphFormat)
{
    FUN_0098C950(text, length, 1, format, paragraphFormat);
}
