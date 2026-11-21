// Candidate for 0x006B3FC0 ChunkPool<8>::Grow.

extern void* DAT_00C355F8;

extern "C" void _invalid_parameter_noinfo();

void* operator_new(unsigned int size);

namespace std {
template<class T>
class vector {
public:
    void push_back(const T& value);
    void resize(unsigned int n);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T* GetAt(unsigned int i) { if (i < size()) return &(*this)[i]; return (T*)&DAT_00C355F8; }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

template<int N>
class ChunkPool {
public:
    std::vector<void*> chunks;
    std::vector<unsigned int> records;
    bool Grow(unsigned int count);
};

// FUNCTION: 0x006B3FC0
template<int N>
bool ChunkPool<N>::Grow(unsigned int count)
{
    unsigned int n = count > 1 ? count : 1;
    char* chunk = (char*)operator_new(n * N);
    if (chunk == 0) {
        return false;
    }
    chunks.push_back((void*)chunk);
    std::vector<unsigned int>& recs = records;
    unsigned int used = recs.size();
    recs.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, chunk = (char*)chunk + N) {
        *(void**)recs.GetAt(used + i) = chunk;
    }
    return true;
}

template bool ChunkPool<8>::Grow(unsigned int count);



