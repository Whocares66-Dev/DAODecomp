#define vector ECStringVector
#define wstring ECStringWideText
#include "ECBase/ECString.h"
#undef wstring
#undef vector

// Each recovered header carries its own partial declarations of the builder
// and string types. Keep those layout-specific declarations local to its model.
#include "../../include/Graphics/MaterialParamSetTemp.h"

#define std MaterialParamStorage
#define ECBase MaterialParamStrings
#define MaterialBuilderTemp MaterialParamBuilderBase
#pragma push_macro("DAO_DECL_WSTRING")
#undef DAO_DECL_WSTRING
#pragma push_macro("DAO_DECL_ECSTRING")
#undef DAO_DECL_ECSTRING
#pragma push_macro("DAO_DECL_MATERIALBUILDERTEMP")
#undef DAO_DECL_MATERIALBUILDERTEMP
#pragma push_macro("DAO_DECL_MATERIALPARAMTEMP")
#undef DAO_DECL_MATERIALPARAMTEMP
#include "Graphics/MaterialParamTemp.h"
#pragma pop_macro("DAO_DECL_MATERIALPARAMTEMP")
#pragma pop_macro("DAO_DECL_MATERIALBUILDERTEMP")
#pragma pop_macro("DAO_DECL_ECSTRING")
#pragma pop_macro("DAO_DECL_WSTRING")
#undef MaterialBuilderTemp
#undef ECBase
#undef std

#define std MaterialInternalParamStorage
#define ECBase MaterialInternalParamStrings
#define MaterialBuilderTemp MaterialInternalParamBuilderBase
#pragma push_macro("DAO_DECL_STRING")
#undef DAO_DECL_STRING
#pragma push_macro("DAO_DECL_WSTRING")
#undef DAO_DECL_WSTRING
#pragma push_macro("DAO_DECL_ECSTRING")
#undef DAO_DECL_ECSTRING
#pragma push_macro("DAO_DECL_MATERIALPARAM")
#undef DAO_DECL_MATERIALPARAM
#pragma push_macro("DAO_DECL_MATERIALPARAMREF")
#undef DAO_DECL_MATERIALPARAMREF
#pragma push_macro("DAO_DECL_MATERIALPARAMVECTOR4ARRAY")
#undef DAO_DECL_MATERIALPARAMVECTOR4ARRAY
#pragma push_macro("DAO_DECL_TEMPLATESHADERPARAM")
#undef DAO_DECL_TEMPLATESHADERPARAM
#pragma push_macro("DAO_DECL_MATERIALBUILDERTEMP")
#undef DAO_DECL_MATERIALBUILDERTEMP
#pragma push_macro("DAO_DECL_MATERIALPASSTEMP")
#undef DAO_DECL_MATERIALPASSTEMP
#pragma push_macro("DAO_DECL_MATERIALINTERNALPARAMTEMP")
#undef DAO_DECL_MATERIALINTERNALPARAMTEMP
#include "Graphics/MaterialInternalParamTemp.h"
#pragma pop_macro("DAO_DECL_MATERIALINTERNALPARAMTEMP")
#pragma pop_macro("DAO_DECL_MATERIALPASSTEMP")
#pragma pop_macro("DAO_DECL_MATERIALBUILDERTEMP")
#pragma pop_macro("DAO_DECL_TEMPLATESHADERPARAM")
#pragma pop_macro("DAO_DECL_MATERIALPARAMVECTOR4ARRAY")
#pragma pop_macro("DAO_DECL_MATERIALPARAMREF")
#pragma pop_macro("DAO_DECL_MATERIALPARAM")
#pragma pop_macro("DAO_DECL_ECSTRING")
#pragma pop_macro("DAO_DECL_WSTRING")
#pragma pop_macro("DAO_DECL_STRING")
#undef MaterialBuilderTemp
#undef ECBase
#undef std

namespace std {
template<class T> inline unsigned int vector<T>::size() const {
    return first == 0 ? 0 : (unsigned int)(last - first);
}
}

namespace std {
template<class T> inline unsigned int vector<T>::capacity() const {
    return first == 0 ? 0 : (unsigned int)(capEnd - first);
}
}

namespace std {
template<class T> inline void vector<T>::push_back(const T& v) {
    if (size() < capacity()) {
        T* p = last;
        *p = v;
        last = p + 1;
    } else {
        insert(end(), v);
    }
}
}

namespace std {
template<class T> inline vector_iterator<T> vector<T>::begin() {
    T* p = first;
    if (p > last) {
        _invalid_parameter_noinfo();
    }
    vector_iterator<T> it;
    it.container = this;
    it.ptr = p;
    return it;
}
}

namespace std {
template<class T> inline vector_iterator<T> vector<T>::end() {
    T* e = last;
    if (first > e) {
        _invalid_parameter_noinfo();
    }
    vector_iterator<T> it;
    it.container = this;
    it.ptr = e;
    return it;
}
}

namespace std {
template<class T> inline T& vector_iterator<T>::operator*() const {
    if (ptr >= container->last) {
        _invalid_parameter_noinfo();
    }
    return *ptr;
}
}

namespace std {
template<class T> inline vector_iterator<T>& vector_iterator<T>::operator++() {
    if (ptr >= container->last) {
        _invalid_parameter_noinfo();
    }
    ptr++;
    return *this;
}
}

namespace std {
template<class T> inline bool vector_iterator<T>::operator!=(const vector_iterator& o) const {
    if (container != o.container) {
        _invalid_parameter_noinfo();
    }
    return ptr != o.ptr;
}
}





class Core {
public:
    template<class T> __declspec(noalias) void GetVectorRange(T** outBegin, T** outEnd);
    template<class T> void VectorClear(int c);
};

// From src/Rendering/0x0050A140_Graphics_MaterialParamSetTemp_ReadAttributes.cpp
// FUNCTION: 0x0050A140
void Graphics::MaterialParamSetTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    while (attributes[i] != 0) {
        if (_wcsicmp(attributes[i], L"Name") == 0) {
            ((ECBase::ECString*)((char*)this + 8))->Assign(attributes[i + 1]);
        }
        i += 2;
    }
}

// From src/Rendering/0x0050BEF0_Graphics_MaterialParamSetTemp_CreateInternalParams.cpp
// FUNCTION: 0x0050BEF0
void Graphics::MaterialParamSetTemp::CreateInternalParams(void* out)
{
    std::vector<unsigned int>* dst = (std::vector<unsigned int>*)out;
    for (std::vector_iterator<unsigned int> it = params.begin(); it != params.end(); ++it) {
        unsigned int v = (unsigned int)((MaterialInternalParamTemp*)*it)->CreateParam();
        dst->push_back(v);
    }
}

// From src/Rendering/0x0050BFB0_Graphics_MaterialParamSetTemp_CreateParams.cpp
// FUNCTION: 0x0050BFB0
void Graphics::MaterialParamSetTemp::CreateParams(void* out)
{
    std::vector<unsigned int>* dst = (std::vector<unsigned int>*)out;
    for (std::vector_iterator<unsigned int> it = unk24.begin(); it != unk24.end(); ++it) {
        unsigned int v = (unsigned int)((MaterialParamTemp*)*it)->CreateArt();
        dst->push_back(v);
    }
}

// From src/Rendering/0x0050C290_Graphics_MaterialParamSetTemp_MaterialParamSetTemp.cpp
// FUNCTION: 0x0050C290
Graphics::MaterialParamSetTemp::MaterialParamSetTemp() : MaterialBuilderTemp(0x1000)
{
}

// From src/Rendering/0x0050C310_Graphics_MaterialParamSetTemp_MaterialParamSetTemp.cpp
// FUNCTION: 0x0050C310
Graphics::MaterialParamSetTemp::~MaterialParamSetTemp()
{
    Core* v = (Core*)&unk24;
    Graphics::MaterialBuilderTemp** last;
    Graphics::MaterialBuilderTemp** first;
    v->GetVectorRange(&first, &last);
    Graphics::MaterialBuilderTemp** p = *(Graphics::MaterialBuilderTemp** volatile*)&first; Graphics::MaterialBuilderTemp** end = last;
    for (; p < end; ++p) { delete *p; }
    v->VectorClear<unsigned int>(0);
}

// From src/Rendering/0x0050C3E0_Graphics_MaterialParamSetTemp_AddInternalParam.cpp
// FUNCTION: 0x0050C3E0
void Graphics::MaterialParamSetTemp::AddInternalParam(unsigned int child)
{
    params.push_back(child);
}
