namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

struct Word {
    unsigned int v;
    Word() : v(0) {}
};

class InputNames {
public:
    class NameByWord {
    public:
        int pad0[11];
        NameByWord(std::wstring s);
        ~NameByWord();
    };
    class WordByName {
    public:
        int pad0[10];
        WordByName(Word defaultValue);
        ~WordByName();
    };
    NameByWord byWord;
    WordByName byName;
public:
    InputNames();
    ~InputNames();
};

// FUNCTION: 0x00882280
InputNames::InputNames() : byWord(std::wstring()), byName(Word()) {
}
