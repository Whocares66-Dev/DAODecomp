# promote-gui (2026-11-24)

Promoted from gen_headers drafts: CameraRig, GUIISOEntry, GameModeFlyCam, GameModeFixed, GameModeCombat,
CameraControllerBase, CameraControllerExplore, GameModeLoading, GuiFSCommand, GuiExternal.

- CameraControllerExplore: Camera/VectorEase.h now includes the real Math/Vector4f.h (it redefined a plain 4-aligned
  one); CameraControllerBase slots GetModeName/GetFocus/GetPivotOffset/IsCameraAboveRoofCutoff typed as the
  overrides need; BeginFocusEase's private view made alignment independent (still MATCH).
- CameraControllerBase and GameModeLoading: size not proven (no size assert).
- Not promoted: class names with no library presence or struct rows are stand-ins from private views (ClassNode,
  StubBase*, BaseA/B/C, Buf, Top, Res, Flag, WStr, MemberName*, IntPair, ...); MovieView/GuiMovieView/GFx* are
  Scaleform (third party); StageEntry is the nested GameModePartyPicker::StageEntry (0x34 bytes);
  ClientOptions and AbilityTargeting drafts are unproven (no size, mostly stand-in views, ClientOptions does not
  compile); ClientExoApp is CClientExoApp (header exists).
