class GMemory { public: static void __stdcall Free(void*) throw(); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int RefCount; };
class GFxASCSSFileLoader : public GRefCountBaseImpl { public: virtual ~GFxASCSSFileLoader() throw() {} int pad[3]; void* unk14; };
class GFxCSSFileLoaderAndParserImpl : public GFxASCSSFileLoader { public: virtual ~GFxCSSFileLoaderAndParserImpl() throw(); };
// Frees the parser allocation before destroying its loader base.
// FUNCTION: 0x009AC610
GFxCSSFileLoaderAndParserImpl::~GFxCSSFileLoaderAndParserImpl() throw() { if (unk14) GMemory::Free(unk14); }

