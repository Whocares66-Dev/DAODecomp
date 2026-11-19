namespace std {
template<class K, class V> struct map {
    struct iter { void* first; V second; };
    int pad;
    iter* find(iter* out, const K* key);
};
}

void __cdecl _invalid_parameter_noinfo();

class GuiMovie {
public:
    char pad0[0x84];
    std::map<unsigned int, int> tokenObservers;
    int unk88;
    bool HasTokenObserverWithID(unsigned int id);
};

// FUNCTION: 0x005191E0
bool GuiMovie::HasTokenObserverWithID(unsigned int id) {
    int cur = unk88;
    std::map<unsigned int, int>::iter buf;
    std::map<unsigned int, int>::iter* it = tokenObservers.find(&buf, &id);
    if (it->first == 0 || it->first != &tokenObservers) {
        _invalid_parameter_noinfo();
    }
    return it->second != cur;
}
