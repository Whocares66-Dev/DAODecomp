#include "../../include/std/bad_exception.h"

std::bad_exception* keep_bad_exception_dtor(std::bad_exception* p)
{
	delete p;
	return new std::bad_exception();
}

// From src/ThirdParty_STL/0x008ECD2E_FUN_008ECD2E.cpp
// FUNCTION: 0x008ECD2E std::bad_exception::~bad_exception
