#ifndef slic3r_TriangleSplittingData_hpp_
#define slic3r_TriangleSplittingData_hpp_

// Compatibility layer with the OrcaSlicer / PrusaSlicer 2.8 TriangleSelector serialization API.
// Bambu Studio stores paint data as std::pair<vector<pair<triangle, first bit>>, bitstream>; the
// texture displacement code ported from OrcaSlicer uses the struct form below. Both hold exactly
// the same information and convert implicitly. Kept free of Model.hpp so TextureDisplacement.hpp
// can be included from Model.hpp without an include cycle.

#include <utility>
#include <vector>

namespace Slic3r {

using TriangleSerializedData = std::pair<std::vector<std::pair<int, int>>, std::vector<bool>>;

struct TriangleBitStreamMapping
{
    int triangle_idx        = -1;
    int bitstream_start_idx = -1;

    TriangleBitStreamMapping() = default;
    TriangleBitStreamMapping(int triangleIdx, int bitstreamStartIdx) : triangle_idx(triangleIdx), bitstream_start_idx(bitstreamStartIdx) {}

    friend bool operator==(const TriangleBitStreamMapping &l, const TriangleBitStreamMapping &r)
    { return l.triangle_idx == r.triangle_idx && l.bitstream_start_idx == r.bitstream_start_idx; }
    friend bool operator!=(const TriangleBitStreamMapping &l, const TriangleBitStreamMapping &r) { return !(l == r); }
};

struct TriangleSplittingData
{
    std::vector<TriangleBitStreamMapping> triangles_to_split;
    std::vector<bool>                     bitstream;

    TriangleSplittingData() = default;
    TriangleSplittingData(const TriangleSerializedData &d) : bitstream(d.second)
    {
        triangles_to_split.reserve(d.first.size());
        for (const std::pair<int, int> &m : d.first)
            triangles_to_split.emplace_back(m.first, m.second);
    }

    TriangleSerializedData to_pair() const
    {
        TriangleSerializedData d;
        d.first.reserve(triangles_to_split.size());
        for (const TriangleBitStreamMapping &m : triangles_to_split)
            d.first.emplace_back(m.triangle_idx, m.bitstream_start_idx);
        d.second = bitstream;
        return d;
    }
    operator TriangleSerializedData() const { return to_pair(); }

    bool empty() const { return triangles_to_split.empty(); }
    void clear() { triangles_to_split.clear(); bitstream.clear(); }

    friend bool operator==(const TriangleSplittingData &l, const TriangleSplittingData &r)
    { return l.triangles_to_split == r.triangles_to_split && l.bitstream == r.bitstream; }
    friend bool operator!=(const TriangleSplittingData &l, const TriangleSplittingData &r) { return !(l == r); }
};

} // namespace Slic3r

#endif // slic3r_TriangleSplittingData_hpp_
