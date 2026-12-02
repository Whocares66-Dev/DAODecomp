#include <sstream>

// The narrow string stream members SpeedTreeLibrary.cpp calls out of line (declared there without a body).
typedef std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> > StringStream;

// FUNCTION: 0x004E1D40 std::basic_stringstream<char,std::char_traits<char>,std::allocator<char>>::~basic_stringstream
template __declspec(noinline) StringStream::~basic_stringstream();

// FUNCTION: 0x004E2500 std::operator<<
template __declspec(noinline) std::ostream &std::operator<< <std::char_traits<char> >(std::ostream &, const char *);

// FUNCTION: 0x004E2710 std::basic_stringstream<char,std::char_traits<char>,std::allocator<char>>::basic_stringstream
template __declspec(noinline) StringStream::basic_stringstream(std::ios_base::openmode);
