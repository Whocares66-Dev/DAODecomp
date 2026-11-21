// Candidate for 0x00842E60 Console::Console::AddFunction.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};

template<class K, class V>
struct map {
    bool insert(const K& key, V* value);
};
}

class String {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

namespace Console {
class Console {
public:
    int unk0;
    std::map<std::wstring, unsigned int> Console_data;
    bool AddFunction(unsigned int func, void* name);
};
}

// FUNCTION: 0x00842E60
bool Console::Console::AddFunction(unsigned int func, void* name)
{
    unsigned int value = func;
    std::wstring key;
    String* sb = (String*)name;
    sb->ToLowerAscii(&key);
    return Console_data.insert(key, &value);
}
