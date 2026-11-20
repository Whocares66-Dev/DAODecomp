namespace std {
template<class K, class V> struct map {
    struct Pair { K first; V second; };
    struct InsertResult { int iter0; int iter1; bool ok; };
    InsertResult insert(const Pair& p);
    bool Add(const K* key, const V* value);
};
}

// Copies key and value into a pair, inserts it, and returns the insertion flag.
// FUNCTION: 0x004DB9D0
bool std::map<int, int>::Add(const int* key, const int* value)
{
    Pair p;
    p.first = *key;
    p.second = *value;
    return insert(p).ok;
}
