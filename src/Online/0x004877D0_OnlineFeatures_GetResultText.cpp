namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    bool FUN_004C0E80(int p);
};

template <class K, class V>
struct map {
    int pad[1];
    V& operator[](const K& key);
};
}

enum ResultCode { RESULT_NONE = 0 };

class OnlineFeatures {
public:
    std::wstring GetResultText(ResultCode key);
private:
    char pad0[0xf0];
    std::map<int, std::wstring> resultText;
};

// FUNCTION: 0x004877D0
std::wstring OnlineFeatures::GetResultText(ResultCode key)
{
    std::wstring& s = resultText[key];
    if (s.FUN_004C0E80(0))
        return resultText[key];
    return resultText[0];
}
