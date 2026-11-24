#define GFILE_OUT_OF_LINE
#include "../../include/GFile.h"

// FUNCTION: 0x0041B8F0
GFile::GFile() throw() { SetRefCountMode(GFC_REFCOUNT_THREADSAFE); }
