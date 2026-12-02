#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadBarrier, _ReadWriteBarrier)
#include "Gff4/File.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/Block.h"
#include "ECBase/ECDynArray.h"
#include "ECMemory/Pools.h"
#include "Map.h"
#include "Stub.h"
#include "CLCDBase.h"
#include <string.h>
#include <algorithm>

// The standard-library members File.cpp and FlatFile.cpp calls out of line (declared there without a body).

typedef std::vector<Gff4::Template> TemplateVector;

// FUNCTION: 0x004DE3C0 std::vector<Gff4::Template>::reserve
template __declspec(noinline) void TemplateVector::reserve(TemplateVector::size_type);

// FUNCTION: 0x004DEC40 std::vector<Gff4::Template>::push_back
template __declspec(noinline) void TemplateVector::push_back(const Gff4::Template &);
