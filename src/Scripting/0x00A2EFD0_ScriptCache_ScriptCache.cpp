namespace std {
class wstring {
public:
    int unk0; wchar_t buf[8]; int length; unsigned capacity;
    wstring(); ~wstring();
    wstring& operator=(const wstring& other);
    __forceinline wchar_t* chars() { return capacity >= 8 ? *(wchar_t**)buf : buf; }
};
template<class T> class vector { int pad[4]; public: vector(unsigned int count); ~vector(); };
}
class ScriptCache {
public:
    std::vector<unsigned int> preloaded;
    std::wstring extension;
    ScriptCache(std::wstring* path);
};
// FUNCTION: 0x00A2EFD0
ScriptCache::ScriptCache(std::wstring* path) : preloaded(0), extension() { extension = *path; }
