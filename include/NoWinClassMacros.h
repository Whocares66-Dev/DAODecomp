// No include guard on purpose: every header that declares these names includes
// it, and each inclusion must undo a windows.h that came in since the last one.
// windows.h defines GetClassInfo, RegisterClass and PlaySound as macros (->
// ...A), which would rename the engine's virtuals of those names and add slots
// to their vftables. Included by every header that declares them; the #undefs
// apply wherever windows.h came first.
#ifdef GetClassInfo
#undef GetClassInfo
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
#ifdef PlaySound
#undef PlaySound
#endif
#ifdef SendMessage
#undef SendMessage
#endif
#ifdef PostMessage
#undef PostMessage
#endif
#ifdef GetObject
#undef GetObject
#endif
