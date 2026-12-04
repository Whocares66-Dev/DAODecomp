#include "ECMemory/StringAllocator.h"
#include <string>

// The pool string's find_*_of members the engine calls out of line (declared in ECBase/ECString.h without a body).
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > PoolString;

// FUNCTION: 0x004C1090 std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>::find_first_of
template __declspec(noinline) PoolString::size_type PoolString::find_first_of(const wchar_t *,
                                                                              PoolString::size_type) const;

// FUNCTION: 0x004C10C0 std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>::find_first_not_of
template __declspec(noinline) PoolString::size_type PoolString::find_first_not_of(const wchar_t *,
                                                                                  PoolString::size_type) const;

// FUNCTION: 0x004C10F0 std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>::find_last_of
template __declspec(noinline) PoolString::size_type PoolString::find_last_of(const wchar_t *,
                                                                             PoolString::size_type) const;

// FUNCTION: 0x004C1120 std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>::find_last_not_of
template __declspec(noinline) PoolString::size_type PoolString::find_last_not_of(const wchar_t *,
                                                                                 PoolString::size_type) const;
