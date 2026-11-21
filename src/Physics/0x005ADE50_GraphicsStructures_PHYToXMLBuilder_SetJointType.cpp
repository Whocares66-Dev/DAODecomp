#include <windows.h>
#include <msxml.h>
#include <iterator>

namespace std {
template<class T>
class vector : public _Container_base {
    char allocator;
    T* first;
    T* last;
    T* limit;

    class iterator : public _Ranit<T, ptrdiff_t, T*, T&> {
        T* pos;
    public:
        __forceinline iterator(T* p, const vector* owner) {
            _SCL_SECURE_VALIDATE(owner && owner->first <= p && p <= owner->last);
            this->_Mycont = owner;
            pos = p;
        }

        __forceinline iterator& operator--() {
            _SCL_SECURE_VALIDATE(this->_Mycont);
            _SCL_SECURE_VALIDATE_RANGE(pos > static_cast<const vector*>(this->_Mycont)->first);
            --pos;
            return *this;
        }

        __forceinline T& operator*() const {
            _SCL_SECURE_VALIDATE(this->_Mycont);
            _SCL_SECURE_VALIDATE_RANGE(pos < static_cast<const vector*>(this->_Mycont)->last);
            return *pos;
        }
    };

public:
    typedef std::reverse_iterator<iterator> reverse_iterator;
    __forceinline iterator end() { return iterator(last, this); }
    __forceinline reverse_iterator rbegin() { return reverse_iterator(end()); }
};
}

namespace GraphicsStructures {
class PHYToXMLBuilder {
    char pad0[8];
    std::vector<IXMLDOMElement*> nodes8;
    int unk18;
    int unk1C;
public:
    bool SetAttribute(IXMLDOMElement* element, const wchar_t* name, const wchar_t* value);
    void SetJointType(int type);
};
}

// FUNCTION: 0x005ADE50
void GraphicsStructures::PHYToXMLBuilder::SetJointType(int type)
{
    static const wchar_t* s_Type = L"Type";
    const wchar_t* value;
    unk1C = type;
    switch (type) {
    case 0: value = L"Cylindrical"; break;
    case 1: value = L"6DOF"; break;
    case 2: value = L"Distance"; break;
    case 3: value = L"Fixed"; break;
    case 4: value = L"PointInPlane"; break;
    case 5: value = L"PointOnLine"; break;
    case 7: value = L"Pulley"; break;
    case 6: value = L"Prismatic"; break;
    case 8: value = L"Revolute"; break;
    case 9: value = L"Spherical"; break;
    default: return;
    }
    SetAttribute(*nodes8.rbegin(), s_Type, value);
}
