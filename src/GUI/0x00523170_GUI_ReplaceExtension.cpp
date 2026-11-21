namespace std {
struct wstring {
    int allocator;
    wchar_t buf[8];
    unsigned size, capacity;
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
    wstring& append(const wstring&);
};
}
namespace ECBase {
struct ECString : std::wstring { ECString Left(int) const; __forceinline int GetLength() const { return size; } };
}
namespace GUI {
// FUNCTION: 0x00523170
ECBase::ECString __stdcall ReplaceExtension(const ECBase::ECString& path, const ECBase::ECString& ext) {
    ECBase::ECString result(path);
    result = result.Left(result.GetLength() - 4);
    result.append(ext);
    return result;
}
}

