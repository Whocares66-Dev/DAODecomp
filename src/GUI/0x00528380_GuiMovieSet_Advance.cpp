namespace std {
struct _Tree_const_iterator {
    void* node;
    int* ptr;
    unsigned char valid;
    void operator++();
};
}

void __cdecl _invalid_parameter_noinfo();

class GuiMovieSet {
public:
    void* Advance(void* iterator);
    int unk0;
    int unk4;
    void* unk8;
    void* unkC;
};

// FUNCTION: 0x00528380
void* GuiMovieSet::Advance(void* iterator)
{
    std::_Tree_const_iterator* it = (std::_Tree_const_iterator*)iterator;
    if (it->valid != 0) {
        it->operator++();
        int v = unk4;
        if (it->node == 0 || it->node != this) {
            _invalid_parameter_noinfo();
        }
        if ((int)it->ptr == v) {
            it->valid = 0;
        } else {
            if (it->node == 0) {
                _invalid_parameter_noinfo();
            }
            if (it->ptr == *(int**)((char*)it->node + 4)) {
                _invalid_parameter_noinfo();
            }
            return (char*)it->ptr + 0xc;
        }
    }
    return unkC;
}
