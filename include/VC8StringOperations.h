#pragma once
#include <string>

// The executable calls these VC8 wide-string operations out of line.
template <> std::basic_string<wchar_t>::basic_string();
template <> std::basic_string<wchar_t>::basic_string(const wchar_t *);
template <> std::basic_string<wchar_t>::basic_string(const std::wstring &);
template <> std::basic_string<wchar_t>::~basic_string();
template <> std::wstring &std::basic_string<wchar_t>::operator=(const std::wstring &);
