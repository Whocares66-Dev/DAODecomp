namespace ECBase { class ECString { public: bool EqualsNoCase(ECString* other); }; }
void __cdecl _invalid_parameter_noinfo();
namespace Renderer { class FrameBufferEffect { public: int unk0, unk4; ECBase::ECString name; }; }
namespace Renderer {
class FrameBufferEffects {
public:
 int unk0; FrameBufferEffect** first; FrameBufferEffect** last;
 __forceinline unsigned Size() const { return first == 0 ? 0 : last - first; }
 __forceinline FrameBufferEffect** Data() {
  FrameBufferEffect** p = first;
  if (Size() != 0) {
   if (p > last) _invalid_parameter_noinfo();
   if (p >= last) _invalid_parameter_noinfo();
   return p;
  }
  return 0;
 }
 FrameBufferEffect* Find(ECBase::ECString* name);
};
}
// FUNCTION: 0x00456CA0
Renderer::FrameBufferEffect* Renderer::FrameBufferEffects::Find(ECBase::ECString* name)
{
 unsigned count = Size();
 FrameBufferEffect** arr = Data();
 unsigned i = 0;
 if (count > 0) {
  do {
   ECBase::ECString* s = &arr[i]->name;
   if (s->EqualsNoCase(name)) return arr[i];
   i = i + 1;
  } while (i < count);
 }
 return 0;
}
