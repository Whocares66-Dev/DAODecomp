#include "OC3Ent/Face/FxString.h"
#include <string.h>
#include <new>
namespace OC3Ent
{
namespace Face
{
template <class T> struct FxArray : FxArrayBase<T>
{
    FxArray(const FxArray &);
};
// Copies an array of strings and their contents.
// FUNCTION: 0x00A133E0
template <> FxArray<FxString>::FxArray(const FxArray &other) : FxArrayBase<FxString>(other.length)
{
    while (length < other.length)
    {
        const FxString *src = other.data + length;
        FxString *dst = data + length;
        new (dst) FxString(*src);
        ++length;
    }
}
} // namespace Face
} // namespace OC3Ent
