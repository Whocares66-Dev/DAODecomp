// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"

typedef GTL::ghash_uncached<GFxResourceId, GFxResourceHandle, GFxResourceId::HashOp>::container MovieResourceSet;
typedef GTL::ghash_node<GFxResourceId, GFxResourceHandle, GFxResourceId::HashOp> MovieResourceNode;
typedef GTL::ghash<GFxResourceId, GFxString> MovieExportTable;
typedef GTL::ghash_node<GFxResourceId, GFxString, GTL::gfixed_size_hash<GFxResourceId> > MovieExportNode;

// FUNCTION: 0x009176A0
GFxMovieDataDef::~GFxMovieDataDef()
{

    pData->OnMovieDataDefRelease();
}

#pragma inline_depth(0)
const GFxTimelineDef::Frame EmitMoviePlaylist(const GFxMovieDataDef& movie, int frame)
{
    return movie.GFxMovieDataDef::GetPlaylist(frame);
}
#pragma inline_depth()

// FUNCTION: 0x00918240 GFxMovieDataDef::GetPlaylist

// FUNCTION: 0x00918260 GFxMovieDataDef::GetInitActions

// FUNCTION: 0x00918300 GFxMovieDataDef::`scalar deleting destructor'

// FUNCTION: 0x00919070 std::ghash_set::set_raw_capacity
template void MovieResourceSet::set_raw_capacity(size_t);

// FUNCTION: 0x00919370 std::ghash_set::set_raw_capacity
template void MovieExportTable::container::set_raw_capacity(size_t);

// FUNCTION: 0x00919970 std::ghash_set::add
template void MovieResourceSet::add<MovieResourceNode>(const MovieResourceNode&, size_t);

// FUNCTION: 0x0091A010 std::ghash_set::add
template void MovieResourceSet::add<MovieResourceNode::node_ref>(const MovieResourceNode::node_ref&, size_t);

// FUNCTION: 0x0091A2D0 std::ghash_set::add
template void MovieExportTable::container::add<MovieExportNode>(const MovieExportNode&, size_t);

// FUNCTION: 0x0091AF70 std::ghash_set::add
template void MovieExportTable::container::add<MovieExportNode::node_ref>(const MovieExportNode::node_ref&, size_t);

// FUNCTION: 0x0091B6A0 GFxMovieDataDef::GetLabeledFrame

// FUNCTION: 0x0091BAD0 std::ghash_set::set
template void MovieExportTable::container::set<MovieExportNode::node_ref>(const MovieExportNode::node_ref&);
