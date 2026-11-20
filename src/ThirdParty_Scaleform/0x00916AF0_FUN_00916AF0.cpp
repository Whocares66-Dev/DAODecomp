struct GFileConstantsData { int pad[19]; int value; };
class GZLibFile { int pad[4]; GFileConstantsData* GFileConstants; public: int vfunction5(); };
// FUNCTION: 0x00916AF0
int GZLibFile::vfunction5() { if (GFileConstants == 0) return -1; return GFileConstants->value; }
