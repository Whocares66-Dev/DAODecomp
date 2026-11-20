// Candidate for 0x004E56E0 CTlkTable::InsertVectorElementAt<CTlkTable::TlkEntry>.

void _invalid_parameter_noinfo();

class CTlkTable {
public:
    struct TlkEntry {
        int a;
        int b;
        int c;
    };
    template<class T> class vector {
    public:
        int unk0;
        T* first;
        T* last;
        void insert(volatile void* ret, vector* self, T* pos, void* value);
        void push_back(void* value);
        unsigned size() const { return this->first == 0 ? 0 : (unsigned)(this->last - this->first); }
        void InsertVectorElementAt(void* value, unsigned index);
    };
};

// FUNCTION: 0x004E56E0
template<class T> void CTlkTable::vector<T>::InsertVectorElementAt(void* value, unsigned index)
{
    if (index < this->size()) {
        T* first = this->first;
        T* last = this->last;
        if (first > last) {
            _invalid_parameter_noinfo();
        }
        struct Pair {
            unsigned a;
            T* b;
        } local;
        local.b = first;
        T* pos = first + index;
        if (pos > this->last || pos < this->first) {
            _invalid_parameter_noinfo();
        }
        this->insert(&local.a, this, pos, value);
        return;
    }
    this->push_back(value);
}

template void CTlkTable::vector<CTlkTable::TlkEntry>::InsertVectorElementAt(void* value, unsigned index);
