void _invalid_parameter_noinfo();

class DefaultSet;

namespace std {
template<class T> struct _Tree_const_iterator {
    ::DefaultSet* owner;
    int* node;
    unsigned char valid;
    void _Inc();
};
}

class DefaultSet {
public:
    int unk0;
    int* head;
    int size;
    int unkC;
    int Next(std::_Tree_const_iterator<int>* it);
};

// FUNCTION: 0x006AD4D0
int DefaultSet::Next(std::_Tree_const_iterator<int>* it)
{
    if (it->valid != 0) {
        it->_Inc();
        int* h = head;
        if (it->owner == 0 || it->owner != this) {
            _invalid_parameter_noinfo();
        }
        if (it->node == h) {
            it->valid = 0;
        } else {
            if (it->owner == 0) {
                _invalid_parameter_noinfo();
            }
            if (it->node == it->owner->head) {
                _invalid_parameter_noinfo();
            }
            return (int)it->node + 0xc;
        }
    }
    return unkC;
}
