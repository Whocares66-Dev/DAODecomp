// The count wrapper default-constructs its VC8 vector base, then resizes it.
// ECBase::ECDynArray<AddInRecord>::GetCount is named at 0x00474FB0.
// The address library currently labels this wrapper std::vector<AddInRecord>::vector.
#include <vector>
struct AddInRecord {
    AddInRecord();
    AddInRecord(const AddInRecord&);
    ~AddInRecord();
    int unk0[169];
};
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
template<class T>
ECDynArray<T>::ECDynArray(unsigned int count) {
    if (count > 0)
        this->resize(count, T());
}
}
// FUNCTION: 0x005F8CD0 ECBase::ECDynArray<AddInRecord>::ECDynArray
template ECBase::ECDynArray<AddInRecord>::ECDynArray(unsigned int);
