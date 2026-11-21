extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Renderer { class SubmissionGroup { public: void Render(void*); }; }
namespace std {
template<class T> struct vector {
 int unk0; T* first; T* last; T* end;
 __forceinline unsigned size() const { if (!first) return 0; return last-first; }
 __forceinline T* data() { if (size()) { T* p = first; if (p > last) _invalid_parameter_noinfo(); if (p >= last) _invalid_parameter_noinfo(); return p; } return 0; }
};
}
namespace Renderer {
class SubmissionQueueProgram { public:
 int pad0[2]; std::vector<SubmissionGroup*> groupsA;
 void UpdateFilteredPasses(); void Render(void*);
};
}
// FUNCTION: 0x0046D0C0
void Renderer::SubmissionQueueProgram::Render(void* items) {
 unsigned n = groupsA.size();
 SubmissionGroup** base = groupsA.data();
 for (unsigned i=0; i<n; ++i) base[i]->Render(items);
 UpdateFilteredPasses();
}

