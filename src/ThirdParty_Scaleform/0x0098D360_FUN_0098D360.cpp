class GFxTextFormat;
class GFxTextParagraphFormat;

// The constructor at 0x0098D410 stores GFxStyledText's vftable.
class GFxStyledText {
public:
    unsigned FUN_0098C6F0(const char*, unsigned, int, const GFxTextFormat*, const GFxTextParagraphFormat*);
    unsigned FUN_0098D360(const char*, unsigned, const GFxTextFormat*, const GFxTextParagraphFormat*);
};

// Forwards UTF-8 text and formatting with the middle flag set to one.
// FUNCTION: 0x0098D360
unsigned GFxStyledText::FUN_0098D360(const char* text, unsigned length, const GFxTextFormat* format, const GFxTextParagraphFormat* paragraphFormat)
{
    return FUN_0098C6F0(text, length, 1, format, paragraphFormat);
}
