// Candidate for 0x005754B0 std::basic_filebuf<wchar_t>::close. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <fstream>

// FUNCTION: 0x005754B0 std::basic_filebuf<wchar_t>::close
template class std::basic_filebuf<wchar_t>;
