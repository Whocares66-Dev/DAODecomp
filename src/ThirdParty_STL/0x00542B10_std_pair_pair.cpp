#include "StringHandlePair.h"
#include "Math/VectorUA4f.h"
#include <utility>

namespace std {

template<>
struct pair<wstring, Math::VectorUA4f> {
    wstring first;
    Math::VectorUA4f second;

    pair(const pair& source);
};

// FUNCTION: 0x00542B10
pair<wstring, Math::VectorUA4f>::pair(const pair& source)
    : first(source.first), second(&source.second)
{
}

}
