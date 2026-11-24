# Cluster HF (HF3 pass): remaining dirty headers

Measuring: scratch/measure.py (not committed) exports master with git archive, collects the units whose transitive
includes contain a changed file, runs daocheck --json on both trees (8 jobs) and compares the matched address sets.

| Header | State | Evidence / blocker |
|---|---|---|
| GuiMovieViewCache.h | done | real std::map<ECString, GPtr<GFxMovieView>>, ECString name, GPtr view (via gfx/GFxPlayer.h); both functions MATCH, names ok |
| RIMTreeManager.h | done (see measurement line below) | private Observable removed; real Messages/Observable.h gets the inline `Observable() { observers = 0; }` the exe has; RIMTreeManager's constructor (0x005DAEB0, 162 bytes) matches with `Messages::Observable()` and the Attribute unit 0x00403280 still matches (115 bytes) |
| M2DA.h | left | real <vector>/<list>/ECList/ECDynArray compile and every byte matches (ECDynArray::FUN_005198D0(true) is Clear's `_Tidy(true)`, ECList::GetFirst/GetNext_0xC the list cursor calls), but FindRow, InsertRowForId and MergePart reference `std::vector<Gff4::StructReader>::s_default2` (0x00C30240): the exe's vector has this static the real std::vector does not, and ECDynArray<T>::s_default is a different name for the checker. A truthful declaration needs a member added to std::vector, i.e. a `namespace std` stand-in; kept as is |
| ScaleformAtlas.h, ScaleformAtlasReader.h | left, mapped | every real piece exists: SimpleXMLBuilder(void*, bool, void*), XMLBuilderBase::StartElement(const ECString&, XMLAttributes&) slot 4, XMLAttributes (Online::StringMap operator[] 0x004889D0 replaces the FindOrDefault), WideStringStream, ECDynArray<ECString> for the names. The atlas map (`DefaultHashMap`, 0x58 bytes with the AtlasKey default) must become ECBase::ECHashMap<ECString, AtlasEntry>, and ScaleformAtlasMap::Insert (0x00526DE0), ScaleformAtlas.cpp and five ScaleformManager units use the stand-in; not done |
| the rest of the list | not attempted | see the report; each one sits on a hand-built layout (GuiMovieSet's Node/ViewRef, LightState on ECDynArray's checked operator[], the D3D shader classes, Graphics.h's 98-function IGraphicsInternal) and needs its own measured slice |
