// Candidate for 0x008ECD2E FUN_008ECD2E. Check: python tools/daocheck.py <this file>
// std::bad_exception's destructor comes from the VC8 header (inline, virtual); the named annotation finds
// the compiled copy by name. Constructing one makes the compiler emit the vftable and the destructors.
#include <exception>

std::bad_exception* keep_bad_exception_dtor(std::bad_exception* p)
{
	delete p;
	return new std::bad_exception();
}

// FUNCTION: 0x008ECD2E std::bad_exception::~bad_exception
