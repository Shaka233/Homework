#pragma once
#include "marching_cubes.hpp"
#include <iostream>


class SDFSerializer {
public:
    void     serialize(const mc::SDF& sdf, std::ostream& out) const;
    mc::SDF* deserialize(std::istream& in) const;
};