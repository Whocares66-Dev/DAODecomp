# Cluster XB: the XML builder base classes (2026-11-24)

Off master 4ca0c9fea. Measured once over the whole reach of every changed header plus every changed file (19 units),
against an export of 4ca0c9fea checked the same way (scratch/xb/measure.py, which resolves relative includes):
master 143 of 152 MATCH, branch 140 of 152, no unit fails to compile, nothing gained, 3 lost, all three name-only
(every byte identical) on one library naming conflict, below.

## XMLParser2::XMLBuilderBase, from the exe

- RTTI: XMLBuilderBase : IBuilder. Derived: Animation::AnimationTreeBuilder, GraphicsStructures::MeshBuilderXML2,
  XMLParser2::SimpleXMLBuilder (: SimpleXMLBuilderHelper, XMLBuilderBase at +0x10), ScaleformAtlasReader
  (: SimpleXMLBuilder). Direct IBuilder classes: SQProgramBuilderXML2, MaterialObjectBuilderXML2,
  MaterialBuilderXML2, MaterialStateBuilderXML2, FontBuilderXML2.
- vftable 0x00B2B6EC, 7 slots: 0 IBuilder's own scalar deleting destructor 0x004727E0 (XMLBuilderBase adds no
  destructor), 1 StartElement 0x008525E0, 2 EndElement 0x00852410, 3 0x00852530, then three empty hooks:
  4 Stub::NoOp_8 0x00738C90, 5 and 6 Stub::NoOp_4 0x00455850.
- The raw handlers forward to the hooks: StartElement builds an XMLAttributes and calls slot 4 (name as an ECString,
  the map); EndElement calls slot 5 with the name as an ECString; slot 3 fills a WideStringStream and calls slot 6.
  The hooks are declared as overloads of the raw handlers' names (StartElement(const ECString&, XMLAttributes&),
  EndElement(const ECString&), CharacterData(WideStringStream&)); slot 4's name is the library's
  ScaleformAtlasReader::StartElement 0x00526E80, which fills it. VC8 keeps the overloads in declaration order here.
- Constructor 0x00852480 takes an IXMLParser* (calls its slot 2, GetExpatParser), resets the expat parser, sets the
  builder as user data and installs the three static callbacks.

structs.csv rows:
- XMLParser2::XMLBuilderBase,0x0,0x4,void*,vftable,"0x008524B6 mov dword ptr [esi], 0xB2B6EC in XMLBuilderBase::XMLBuilderBase"
- XMLParser2::XMLBuilderBase,0x4,0x4,void*,parser,"0x008524C8 mov dword ptr [esi + 4], eax in XMLBuilderBase::XMLBuilderBase (the result of IXMLParser slot 2, then passed to XML_ParserReset)"
- (size 8: SimpleXMLBuilder's XMLBuilderBase subobject is at +0x10 (vftable_at_10 0x00B2B6C0) and its own fields start at +0x18)

## Headers

- include/XMLParser2/XMLBuilderBase.h: the real class on the real IBuilder.h and IXMLParser.h (its private IBuilder
  with void* signatures and the vf10/vf14/vf18 placeholders are gone).
- include/XMLParser2/XMLAttributes.h (new): XMLAttributes : Online::NameValueMap, built from an empty name, destructor
  0x004847A0.
- include/Online/NameValueMap.h: its map is the engine's Crc32Wide-hashed hash_map<ECString, ECString> (FF's
  ECStringHashParams), with operator[] out of line (0x004889D0); the constructor (ECString by value, 0x00489200) is
  declared.
- include/XMLParser2/ExpatApi.h (new): the four expat calls the builders make.
- include/XMLParser2/SimpleXMLBuilder.h: on the real IBuilder.h/XMLBuilderBase.h/IXMLParser.h; its private IBuilder,
  XMLBuilderBase, XMLParserBase and XMLParser copies are gone. SimpleXMLBuilderHelper stays a view in this header (one
  vftable slot, as the exe has it): the real SimpleXMLBuilderHelper.h includes Resources.h (fork CG2's).
- include/Graphics/MaterialObjectBuilderXML2.h: on the real IBuilder.h (its copy, with const wchar_t* signatures, is
  gone); it keeps a view of XMLBuilderBase's three static callbacks, because the real XMLBuilderBase.h needs the real
  ECString, which this header still replaces (the MaterialObject cluster).
- include/Graphics/MaterialStateBuilderXML2.h: the #define IBuilder / #define wstring renames around
  XMLBuilderBase.h are gone.

## Units

- src/Resources/XMLBuilderBase.cpp: all 7 functions MATCH on the real headers (its private XMLParserFactory,
  basic_stringstream, hash_map, NameValueMap and XMLAttributes copies are gone; the stream is the real
  WideStringStream).
- MaterialBuilderXML2's constructor 0x0050C670 moved into src/Rendering/MaterialBuilderXML2.cpp (its address range)
  and MATCHes there; its file is deleted (it carried private SynchSafePointer, vector and ParserFactory copies).
- AnimationTreeBuilder (0x008176F0, 0x00817AA0), MeshBuilderXML2 (0x00581200, 0x00581550, 0x005831F0), SimpleXMLBuilder
  and MaterialObjectBuilderXML2: their classes override the real base's signatures; the #define IBuilder renames in
  three files are gone. SimpleXMLBuilder.cpp no longer defines a private DestroyXMLParser body (0x00851640 is declared).

## The one naming conflict (send to addr-lib)

IBuilder's slot 3 has two names in the library: CharacterData for FontBuilderXML2 0x0055D2D0 and SQProgramBuilderXML2
0x00473F60, Characters for XMLBuilderBase 0x00852530 and MeshBuilderXML2 0x0057FE60. All four override the same
IBuilder slot (vftable offset +0xC), and C++ gives one slot one name across IBuilder's hierarchy. CharacterData is the
name: XMLBuilderBase's static callback for it is CharacterDataCallback 0x00472490 (as StartElementCallback and
EndElementCallback feed StartElement and EndElement), and expat's handler is XML_SetCharacterDataHandler. Proposed:
- 0x00852530 XMLParser2::XMLBuilderBase::Characters -> XMLParser2::XMLBuilderBase::CharacterData
- 0x0057FE60 GraphicsStructures::MeshBuilderXML2::Characters -> GraphicsStructures::MeshBuilderXML2::CharacterData

Until then three functions with identical bytes fail on these names: ~SimpleXMLBuilder 0x008521D0 and the two
MeshBuilderXML2 functions 0x00581550 and 0x005831F0 (their vftable stores reference slot 3). After the rename,
0x0057FE60's own file (it defines Characters on a private class) moves to CharacterData.

## Not done

- MaterialLogicBlock (item 2): tried and reverted. On the real ECDynArray, 4 of MaterialLogicBlock.cpp's 9 functions
  get worse (Validate, SelectTechnique, GetMemoryFootprint, VisitShaders) and AddChild needs the folded push_back
  0x0049D170 through `add ecx,4`. The exe re-tests the start pointer and re-reads the end inside each element read
  after the loop condition already tested them (VisitShaders 0x00507500 +0x2B..+0x39); ECDynArray.h's GetOrDefault
  (`first && n < size()` with VC8's size()) lets VC8 drop those tests, while the private view's Size() (an inline
  function with its own early return, `if (!first) return 0; return last - first;`) keeps them. So the original's
  inline element read was written like that view: a question for ECDynArray.h's owner (measure its whole reach),
  before MaterialLogicBlock.h and MaterialSemantic.h's second copy can move. MaterialLogicTemp.cpp waits on it.
- ScaleformAtlasReader.h keeps its own IBuilder/XMLBuilderBase/SimpleXMLBuilder copies: it also replaces std::wstring
  and std::vector, and ScaleformAtlas.cpp includes it under `#define std`; it moves with the ScaleformAtlas cluster
  (its StartElement 0x00526E80 is XMLBuilderBase's slot 4).
- MaterialObjectBuilderXML2.h's fake ECString, MaterialStateBuilderXML2.h's fake strings and `#define std`, and the
  AnimationTreeBuilder / MeshBuilderXML2 private class copies (one per file) are the next steps: one real header per
  builder class.
