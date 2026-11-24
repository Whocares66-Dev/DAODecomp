# Cluster HE: engine header cleanup

Done (measured against master via git archive, all reach files, 8 jobs):
- GUICursor*Message.h (12) and GUICanDeleteSSMessage.h: private Messages::ClassInfo/GameMessage/Message removed, they
  include Messages/GameMessage.h or Messages/Message.h. Their units follow the real base: InitType returns void (the
  old copies returned void*; bytes unchanged), ClassInfo has `id` not `name`, Read for Read_UInt. The GUICanDeleteSS
  handler unit lost its `#define Messages` rename. 49 files, MATCH 101 master / 101 branch, none broken.
- Renderer/ScaleformRenderer/FillStyle.h: GMatrix2D from gfx/GMatrix2D.h. 7 files, 13 / 13.

Left, with the blocker:
- GUI/ScaleformTokenObserver.h: using SmartData/TokenStringReplacer.h drags in TokenPath.h's std::wstring stand-in and
  Observer.h's `#define std` trick (both other headers still dirty), and its private stdext::hash_map collides with the
  real <hash_map>. Also needs TokenStringObserver::Refresh 0x005C7CE0 added to the real header. Do after TokenPath.h.
- Graphics.h: `class Graphics` is the engine's graphics object (g_graphics, GetCurrentDriver...) and also the namespace of
  the real Graphics/* headers: the name clash itself is the problem (units already carry `#define Graphics ...`
  workarounds). Needs the engine class renamed/settled first.
- G2DA.h: C2DASource there differs from include/C2DASource.h (inline dtor, vf14 int, GetStringByIndices std::wstring*),
  and G2DA/M2DA use std::wstring stand-ins; needs C2DASource settled from the exe (see dev/2026-11-24-tail-T1.md).
- GuiMovieSet.h, GuiMovieViewCache.h: stand-in std::wstring/std::map/GuiMovie struct; no real GuiMovie header exists.
- GUI/ScaleformAtlas.h, ScaleformAtlasReader.h: std::wstring/vector stand-ins throughout their units; the real
  XMLParser2/SimpleXMLBuilder.h exists, but the reader's StartElement is written over wstring/wistream hacks and needs
  rewriting on ECString/ECDynArray.
