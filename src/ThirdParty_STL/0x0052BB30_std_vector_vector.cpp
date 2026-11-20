struct GuiMovieEntry {
    GuiMovieEntry();
    GuiMovieEntry(const GuiMovieEntry& other);
    ~GuiMovieEntry();
    int pad[5];
};
namespace std {
template <class T> struct vector {
    int unk0; T* _Myfirst; T* _Mylast; T* _Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void _Tidy() throw(); ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}
class GuiMovieEntryVector : public std::vector<GuiMovieEntry> {
public: GuiMovieEntryVector(unsigned int n);
};
// FUNCTION: 0x0052BB30
GuiMovieEntryVector::GuiMovieEntryVector(unsigned int n) {
    if (n > 0) resize(n, GuiMovieEntry());
}
