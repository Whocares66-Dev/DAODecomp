class Core { public: int VectorIndexOf(unsigned int* value); };
namespace std { template<class T> class vector { public: void push_back(T* value); int unk0; }; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* first; T* last; int unkC;
    int FindOrAppend(unsigned int* value);
};
}
// FUNCTION: 0x0076B540
int ECBase::ECDynArray<unsigned int>::FindOrAppend(unsigned int* value) {
    int index = ((Core*)(void*)this)->VectorIndexOf(value);
    if (index != -1) {
        return index;
    }
    int result = first == 0 ? 0 : (int)(last - first);
    push_back(value);
    return result;
}

