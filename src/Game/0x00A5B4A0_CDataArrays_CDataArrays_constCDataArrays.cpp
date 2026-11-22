
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x00A5B4A0 CDataArrays::CDataArrays(const CDataArrays&). Check: python tools/daocheck.py <this file>

#include <windows.h>

void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace std {
    class wstring {
    public:
        wstring(const wchar_t* s);
        ~wstring();
        int pad[7];
    };
    template<class T> class vector {
    public:
        vector(const vector<T>& other);
        void _Tidy() throw();
        ~vector();
        int pad[4];
    };
}

namespace GraphicsStructures {
    template<class T> class Array {
    public:
        ~Array();
        int pad[3];
    };
}

namespace Math {
    struct Vector4f { float x, y, z, w; };
}

namespace ECBase {
    template<class T> class ECDynArray {
    public:
        ECDynArray(const ECDynArray<T>& other);
        ECDynArray(void* other);
        ~ECDynArray();
        int pad[3];
    };
}

namespace ECBase {
    template<> class ECDynArray<void*> {
    public:
        ECDynArray(const ECDynArray<void*>& other);
        int pad[4];
    };
    template<> class ECDynArray<std::wstring> {
    public:
        ECDynArray(const ECDynArray<std::wstring>& other);
        int pad[4];
    };
}

class CDataArrays {
public:
    CDataArrays(const CDataArrays& other);
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    std::vector<unsigned int>* integers;
    std::vector<unsigned int>* floats;
    std::vector<unsigned int>* flags;
    std::vector<void*>* objects;
    std::vector<std::wstring>* strings;
    GraphicsStructures::Array<int>* vectors;
    ECBase::ECDynArray<Math::Vector4f>* quaternions;
};

// FUNCTION: 0x00A5B4A0
CDataArrays::CDataArrays(const CDataArrays& other)
{
    const CDataArrays* src = &other;
    flags = floats = integers = 0;
    objects = 0;
    strings = 0;
    vectors = 0;
    quaternions = 0;
    if (src->integers != 0) {
        integers = new std::vector<unsigned int>(*src->integers);
    }
    if (src->floats != 0) {
        std::vector<void*>* oldFloats = (std::vector<void*>*)floats;
        if (oldFloats != 0) {
            oldFloats->_Tidy();
            operator_delete(oldFloats);
        }
        floats = new std::vector<unsigned int>(*src->floats);
    }
    if (src->flags != 0) {
        std::vector<void*>* oldFlags = (std::vector<void*>*)flags;
        if (oldFlags != 0) {
            oldFlags->_Tidy();
            operator_delete(oldFlags);
        }
        flags = new std::vector<unsigned int>(*src->flags);
    }
    if (src->objects != 0) {
        std::vector<void*>* oldObjects = objects;
        if (oldObjects != 0) {
            oldObjects->_Tidy();
            operator_delete(oldObjects);
        }
        objects = (std::vector<void*>*)new ECBase::ECDynArray<void*>(*(ECBase::ECDynArray<void*>*)src->objects);
    }
    if (src->strings != 0) {
        std::vector<std::wstring>* oldStrings = strings;
        if (oldStrings != 0) {
            oldStrings->~vector();
            operator_delete(oldStrings);
        }
        strings = (std::vector<std::wstring>*)new ECBase::ECDynArray<std::wstring>(*(ECBase::ECDynArray<std::wstring>*)src->strings);
    }
    if (src->vectors != 0) {
        GraphicsStructures::Array<int>* oldVectors = vectors;
        if (oldVectors != 0) {
            oldVectors->~Array();
            operator_delete(oldVectors);
        }
        vectors = (GraphicsStructures::Array<int>*)new ECBase::ECDynArray<Math::Vector4f>((void*)src->vectors);
    }
    if (src->quaternions != 0) {
        ECBase::ECDynArray<Math::Vector4f>* oldQuat = quaternions;
        if (oldQuat != 0) {
            oldQuat->~ECDynArray();
            operator_delete(oldQuat);
        }
        quaternions = new ECBase::ECDynArray<Math::Vector4f>(*src->quaternions);
    }
}

