#pragma once
// windows.h defines GetClassInfo and RegisterClass as macros (-> ...A), which would rename the engine's virtuals of those names
// and add slots to their vftables. Included by every header that declares them; the #undefs apply wherever windows.h came first.
#ifdef GetClassInfo
#undef GetClassInfo
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
