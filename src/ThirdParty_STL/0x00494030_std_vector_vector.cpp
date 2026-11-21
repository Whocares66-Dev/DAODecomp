#include "LockerDownloadRequest.h"  // verified class header (tools/adopt.py)
namespace std {

}



namespace std {
template <class T>
struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}

class LockerDownloadRequestVector : public std::vector<LockerDownloadRequest> {
public:
    LockerDownloadRequestVector(unsigned int n);
};

// FUNCTION: 0x00494030
LockerDownloadRequestVector::LockerDownloadRequestVector(unsigned int n) {
    if (n > 0)
        resize(n, LockerDownloadRequest());
}
