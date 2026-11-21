enum TokenKind {
    Identifier = 0,
    Whitespace = 2,
    Comma = 5,
    OpenBrace,
    CloseBrace,
    Semicolon,
    Colon,
    EndOfInput,
    NoToken
};

struct Token {
    TokenKind type;
    const wchar_t* start;
    unsigned length;
};

struct Lexer {
    const wchar_t* begin;
    const wchar_t* end;
    Token current;
    unsigned line, column;
    unsigned unk1C, unk20;

    Token FUN_009A8DB0();
};

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size, packedCapacity;

    void FUN_009A9BA0(unsigned);

    __forceinline void Append(const T& item) {
        unsigned count = size + 1;
        FUN_009A9BA0(count);
        data[count - 1] = item;
    }
};

class GFxTextFormat;
typedef GArrayDataBase<GFxTextFormat*> Formats;

template<class C> struct CSSHandler {
    virtual ~CSSHandler();
    virtual void OnSelector(Token* selector, Formats* formats) = 0;
    virtual void OnEndRule(Formats* formats) = 0;
    virtual void OnDeclaration(Token* property, GArrayDataBase<Token>* values,
                               Formats* formats) = 0;
};

struct StyleParseState {
    Token selector, property;
    GArrayDataBase<Token> values;
    bool partialSelector, readingValue;
    unsigned line, column;

    char FUN_009AB2F0(const wchar_t*, unsigned, CSSHandler<wchar_t>*, Formats*);
};

// Parses wide CSS text and reports selectors, declarations, and rule endings to the handler.
// FUNCTION: 0x009AB2F0
char StyleParseState::FUN_009AB2F0(const wchar_t* text, unsigned length,
                                    CSSHandler<wchar_t>* handler, Formats* formats) {
    Lexer lexer;
    lexer.begin = text;
    lexer.end = text + length;
    lexer.current.type = NoToken;
    lexer.current.start = 0;
    lexer.current.length = 0;
    lexer.line = 1;
    lexer.column = 1;
    lexer.unk1C = 0;
    lexer.unk20 = 0;

    bool haveLookahead = false;
    enum State { ReadSelector, ReadProperty, ReadValue, Finished, Failed };
    State state;
    Token token;
nextSelector:
    state = ReadSelector;
    while (state != Failed) {
        token = lexer.FUN_009A8DB0();
        if (token.type == EndOfInput)
            state = Finished;

        switch (state) {
        case ReadSelector:
            switch (token.type) {
            case Identifier:
                if (!partialSelector) {
                    selector = token;
                    token = lexer.FUN_009A8DB0();
                    if (token.type == Colon) {
                        selector.length += token.length;
                        partialSelector = true;
                        break;
                    }
                    haveLookahead = true;
                } else {
                    selector.length += token.length;
                }
                handler->OnSelector(&selector, formats);
                if (!haveLookahead)
                    token = lexer.FUN_009A8DB0();
                else
                    haveLookahead = false;
                if (token.type == Whitespace)
                    token = lexer.FUN_009A8DB0();

                switch (token.type) {
                case Comma:
                    partialSelector = false;
                    goto nextSelector;
                case OpenBrace:
                    state = ReadProperty;
                    partialSelector = false;
                    break;
                default:
                    state = Failed;
                    break;
                }
                break;
            case Whitespace:
                if (partialSelector)
                    state = Failed;
                break;
            default:
                state = Failed;
                break;
            }
            break;

        case ReadProperty:
            switch (token.type) {
            case Identifier:
                property = token;
                token = lexer.FUN_009A8DB0();
                if (token.type == Whitespace)
                    token = lexer.FUN_009A8DB0();
                state = token.type == Colon ? ReadValue : Failed;
                break;
            case Whitespace:
                break;
            case CloseBrace:
                handler->OnEndRule(formats);
                state = ReadSelector;
                break;
            default:
                state = Failed;
                break;
            }
            break;

        case ReadValue:
            switch (token.type) {
            case CloseBrace:
                handler->OnDeclaration(&property, &values, formats);
                handler->OnEndRule(formats);
                readingValue = false;
                state = ReadSelector;
                break;
            case Semicolon:
                handler->OnDeclaration(&property, &values, formats);
                readingValue = false;
                state = ReadProperty;
                break;
            default:
                if (!readingValue) {
                    values.FUN_009A9BA0(0);
                    readingValue = true;
                    if (token.type == Whitespace)
                        token = lexer.FUN_009A8DB0();
                    line = lexer.line;
                    column = lexer.column;
                }
                values.Append(token);
                break;
            }
            break;

        default:
            goto done;
        }
    }
done:
    return state == Finished;
}

