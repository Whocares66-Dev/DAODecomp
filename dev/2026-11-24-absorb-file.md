# absorb_file.py: state at hand-over (2026-11-24)

Branch worktree-agent-a3ce70b6185595a84. Done and committed: pointer-cast repair (C2440/C2664), cl-layout members (base classes,
anonymous unions), array members keep their name, VC8VectorFirst/Last for private vector first/last, vector stand-in pad
shrink (12 -> 16 bytes), redefinition retry (C2011/C2990), SmartData pre-pass, template-member files as explicit
instantiations, --force, --processes (threads are faster on 20 cores), build/ mkdir, one retry on exceptions.

Open items:
- Private ECDynArray members as real ECDynArray members: not started. The stand-in is removed and its members renamed by
  offset; a member the exe builds through the ECDynArray constructor stays whatever type the private class declared.
- Field mapping: private fields beyond the real class end (AnimModelLods, CClientOptions, TokenManager) are reported in
  --missing, not mapped (the header needs the member). Private statics (s_exitCode, s_instance) and stand-in vector
  helpers (Ptr, checked, Size) have no mapping; non-template ECDynArray/Attribute stand-ins with unknown T are not
  retyped (absorb_smartdata's retype is used only for Attribute, argument from the library names).
- Conversions: only pointer-to-pointer casts are repaired. Reference, string and by-value conversions (C2664 to `const T&`,
  Vector4f by value C2719) are not.
- Template-member leftovers (7 of 39): 0x005E3D00, 0x0062D0E0, 0x00635100, 0x006B3E80 (ECDynArray constructors: the
  instantiation compiles but does not match; the element type is a SmartData Attribute, the pre-pass combination was
  tried), 0x007B2830 (s_default element type differs), 0x004A68B0 and 0x00A2DAE0 (instantiation compiles, bytes differ).
- Header-side causes (not tool bugs): signatures in headers that disagree with the exe (SoundEventInstance::IsPlaying
  int vs bool, CClientExoApp::GetCreatureById non-static): listed by --missing as "signature in the header differs".
