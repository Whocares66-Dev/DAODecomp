#include <map>
#include <string>
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}
// FUNCTION: 0x00810A60 std::map<std::basic_string<wchar_t>,Multithreading::SynchSafePointer<int>>::operator[]
template class std::map<std::wstring, Multithreading::SynchSafePointer<int> >;
