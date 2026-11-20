#include <vector>

class unk_ptr {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual ~unk_ptr();
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T*> {
public:
    void DestroyAll(char freeStorage);
};
}

// FUNCTION: 0x0068F840
void ECBase::ECDynArray<unk_ptr>::DestroyAll(char freeStorage)
{
    unsigned int n = (&*this->_Myfirst == 0) ? 0 : (unsigned int)(this->_Mylast - this->_Myfirst);
    for (unsigned int i = 0; i < n; ++i) {
        unk_ptr* p = (*this)[i];
        if (p != 0) {
            delete p;
        }
    }
    if (freeStorage) {
        erase(begin(), end());
        std::vector<unk_ptr*>().swap(*this);
        return;
    }
    resize(0);
}
