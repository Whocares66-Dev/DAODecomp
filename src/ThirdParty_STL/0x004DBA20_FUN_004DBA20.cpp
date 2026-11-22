#include "Gff4/Template.h"
#include <algorithm>

namespace Gff4 {
bool operator==(const Template&, const Template&);
}

class TemplateVector : public std::vector<Gff4::Template> {
public:
 int FUN_004DBA20(Gff4::Template* entry);
};
// Finds the index of a matching template, or returns -1.
// FUNCTION: 0x004DBA20
int TemplateVector::FUN_004DBA20(Gff4::Template* entry) {
 std::vector<Gff4::Template>* v = this;
 std::vector<Gff4::Template>::iterator it = std::find(v->begin(), v->end(), *entry);
 if (it == v->end()) return -1;
 return it - v->begin();
}
