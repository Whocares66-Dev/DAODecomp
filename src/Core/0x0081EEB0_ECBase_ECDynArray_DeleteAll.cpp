#include <vector>
namespace ECBase {
class Elem { public: virtual ~Elem(); };
template<class T> class ECDynArray : public std::vector<void*> {
public:
    void DeleteAll(bool erase);
};
}
// FUNCTION: 0x0081EEB0
void ECBase::ECDynArray<ECBase::Elem*>::DeleteAll(bool erase)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        Elem* p = (Elem*)(*this)[i];
        if (p != 0) {
            delete p;
        }
    }
    if (erase) {
        clear();
        std::vector<void*>().swap(*this);
    } else {
        resize(0, 0);
    }
}
