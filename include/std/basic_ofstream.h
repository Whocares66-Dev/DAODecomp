#pragma once

namespace std {
// These facet bases occur only as bases in the executable, with no standalone
// vftables. Keep their SDK layout while avoiding unused base vtable emission.
class __declspec(novtable) codecvt_base;
struct __declspec(novtable) ctype_base;
}

#include <fstream>

// The VC8 SDK supplies the complete basic_ofstream declaration, including its
// basic_ostream base, virtual basic_ios base and typed basic_filebuf member.
