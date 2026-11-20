namespace std {
struct Tmp12 {
    int a;
    int b;
    int c;
};

template<class T> struct set {
    Tmp12 FUN_00870710(const T* value);
    void Insert(const T* value) {
        FUN_00870710(value);
    }
    int pad[4];
};
}

// FUNCTION: 0x00870780 std::set<unsigned int>::Insert
template class std::set<unsigned int>;
