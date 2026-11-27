#include "GraphicsStructures/VertexElement.h"
#include "ECBase/ECDynArray.h"

template<> inline __declspec(noinline) void std::vector<ECBase::ECDynArray<unsigned int> >::_Tidy() {
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template<> inline __declspec(noinline) void std::vector<ECBase::ECDynArray<unsigned int> >::resize(size_type _Newsize) {
    resize(_Newsize, ECBase::ECDynArray<unsigned int>());
}

namespace GraphicsStructures {
VertexElement* __cdecl GroupVertexElementsByStream(VertexElement* elements, unsigned int count);
}

// FUNCTION: 0x0053B750
GraphicsStructures::VertexElement* __cdecl GraphicsStructures::GroupVertexElementsByStream(VertexElement* elements, unsigned int count) {
    VertexElement* out = new VertexElement[count + 1];
    ECBase::ECDynArray<ECBase::ECDynArray<unsigned int> > groups(0);
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int sz = groups.size();
        if (static_cast<unsigned int>(elements[i].stream) >= sz) {
            groups.resize(elements[i].stream + 1);
        }
        groups[elements[i].stream].push_back(i);
    }
    unsigned int outIndex = 0;
    unsigned int groupCount = groups.size();
    for (unsigned int g = 0; g < groupCount; ++g) {
        unsigned int n = groups[g].size();
        for (unsigned int j = 0; j < n; ++j) {
            out[outIndex++] = elements[groups[g][j]];
        }
    }
    out[count] = elements[count];
    delete[] elements;
    return out;
}
