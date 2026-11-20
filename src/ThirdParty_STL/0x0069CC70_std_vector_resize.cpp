namespace std {
struct wstring { wstring(); wstring(const wstring&); ~wstring(); int pad[7]; };
template<class T> struct vector;
template<> struct vector<wstring> {
    void resize(unsigned int n, wstring v);
    void resize(unsigned int n);
};
void vector<wstring>::resize(unsigned int n) { resize(n, wstring()); }
}
// FUNCTION: 0x0069CC70 std::vector<std::wstring>::resize
