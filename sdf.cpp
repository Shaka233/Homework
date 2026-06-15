#include "sdf.hpp"
#include <vector>


BaseSDF::BaseSDF() : position{0.0, 0.0, 0.0} {}

mc::point BaseSDF::to_local(mc::point p) const {
    return {
        p.x - position.x,
        p.y - position.y,
        p.z - position.z
    };
}

//shapes

SphereSDF::SphereSDF(double radius) : radius(radius) {}

double SphereSDF::operator()(mc::point p) const {
    return mc::sdf_sphere(to_local(p), radius);
}


BoxSDF::BoxSDF(mc::point dims) : dims(dims) {}

double BoxSDF::operator()(mc::point p) const {
    return mc::sdf_box(to_local(p), dims);
}


TorusSDF::TorusSDF(double r1, double r2) : r1(r1), r2(r2) {}

double TorusSDF::operator()(mc::point p) const {
    return mc::sdf_torus(to_local(p), r1, r2);
}

//functions

UnionSDF::UnionSDF(const mc::SDF& a, const mc::SDF& b) : a(&a), b(&b) {}

double UnionSDF::operator()(mc::point p) const {
    return mc::sdf_union((*a)(p), (*b)(p));
}


IntersectionSDF::IntersectionSDF(const mc::SDF& a, const mc::SDF& b) : a(&a), b(&b) {}

double IntersectionSDF::operator()(mc::point p) const {
    return mc::sdf_intersection((*a)(p), (*b)(p));
}


DifferenceSDF::DifferenceSDF(const mc::SDF& a, const mc::SDF& b) : a(&a), b(&b) {}

double DifferenceSDF::operator()(mc::point p) const {
    return mc::sdf_difference((*a)(p), (*b)(p));
}


SoftUnionSDF::SoftUnionSDF(const mc::SDF& a, const mc::SDF& b, double k) : a(&a), b(&b), k(k) {}

double SoftUnionSDF::operator()(mc::point p) const {
    return mc::sdf_union_soft((*a)(p), (*b)(p), k);
}


SoftUnionNSDF::SoftUnionNSDF(double k) : k(k) {}

void SoftUnionNSDF::add(const mc::SDF& sdf) {
    children.push_back(&sdf);
}

double SoftUnionNSDF::operator()(mc::point p) const {

    std::vector<double> vals;
    vals.reserve(children.size());

    for (const mc::SDF* child : children)
        vals.push_back((*child)(p));

    return mc::sdf_union_soft_n(vals.data(), vals.size(), k);
}


TwistYSDF::TwistYSDF(const mc::SDF& child, double angle) : child(&child), angle(angle) {}

double TwistYSDF::operator()(mc::point p) const {
    return (*child)(mc::twist_Y(to_local(p), angle));
}


RotateYSDF::RotateYSDF(const mc::SDF& child, double angle) : child(&child), angle(angle) {}

double RotateYSDF::operator()(mc::point p) const {
    return (*child)(mc::rotate_Y(to_local(p), angle));
}