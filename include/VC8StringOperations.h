#pragma once
// Formerly the body-less std::wstring constructor/destructor specializations: the strings that called them out of
// line are ECBase::ECString (its out-of-line constructor and destructor, 0x004C0D90 / 0x004C0DB0). Now only
// <string>, kept so its includers see the same declarations in the same order.
#include <string>
