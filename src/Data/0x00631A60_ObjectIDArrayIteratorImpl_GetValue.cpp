void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    const T& operator[](unsigned int i) const {
        if (i < size()) {
            if (!(i < size())) {
                _invalid_parameter_noinfo();
            }
            return *(first + i);
        }
        return s_default;
    }
};
}

class CCObject {
public:
    virtual void vfunc0();
};

class CClientExoApp {
public:
    int pad0[0xcc / 4];
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
namespace SmartData {
extern int g_nullAttribute;
}

namespace SmartData {
class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl();
    virtual void MoveNext() = 0;
    virtual bool IsValid() = 0;
    virtual unsigned int GetKey() = 0;
    virtual void* GetValue() = 0;
};
}

class ObjectIDArrayIteratorImpl : public SmartData::MemberIteratorImpl {
public:
    ECBase::ECDynArray<unsigned int>* arr;
    unsigned int index;
    virtual ~ObjectIDArrayIteratorImpl();
    virtual void MoveNext();
    virtual bool IsValid();
    virtual unsigned int GetKey();
    virtual void* GetValue();
};

// FUNCTION: 0x00631A60
void* ObjectIDArrayIteratorImpl::GetValue()
{
    CCObject* o = g_clientExoApp->GetObjectById((*arr)[index]);
    if (o != 0) {
        return (char*)o + 0x34;
    }
    return &SmartData::g_nullAttribute;
}
