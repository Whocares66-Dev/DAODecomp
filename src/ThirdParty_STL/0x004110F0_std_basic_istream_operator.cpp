// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x0040B030 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::_Sentry cannot be right because the VC8 istream header calls std::basic_istream<wchar_t,std::char_traits<wchar_t>>::sentry::sentry; explicit instantiation produces identical bytes and the sole reference mismatch is this constructor name.
#include <istream>
// FUNCTION: 0x004110F0 std::basic_istream<wchar_t,std::char_traits<wchar_t>>::operator>>
template class std::basic_istream<wchar_t, std::char_traits<wchar_t>>;
