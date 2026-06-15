#pragma once
#include "marching_cubes.hpp"
#include <vector>


class BaseSDF : public mc::SDF {
public:
    mc::point position;

    BaseSDF();

protected:
    mc::point to_local(mc::point p) const;
};

//shapes

class SphereSDF : public BaseSDF {
public:
    double radius;

    explicit SphereSDF(double radius = 1.0);
    double operator()(mc::point p) const override;
};


class BoxSDF : public BaseSDF {
public:
    mc::point dims;

    explicit BoxSDF(mc::point dims = {1.0, 1.0, 1.0});
    double operator()(mc::point p) const override;
};


class TorusSDF : public BaseSDF {
public:
    double r1;
    double r2;

    TorusSDF(double r1 = 1.0, double r2 = 0.25);
    double operator()(mc::point p) const override;
};

//functions

class UnionSDF : public BaseSDF {
public:
    const mc::SDF* a;
    const mc::SDF* b;

    UnionSDF(const mc::SDF& a, const mc::SDF& b);
    double operator()(mc::point p) const override;
};


class IntersectionSDF : public BaseSDF {
public:
    const mc::SDF* a;
    const mc::SDF* b;

    IntersectionSDF(const mc::SDF& a, const mc::SDF& b);
    double operator()(mc::point p) const override;
};


class DifferenceSDF : public BaseSDF {
public:
    const mc::SDF* a;
    const mc::SDF* b;

    DifferenceSDF(const mc::SDF& a, const mc::SDF& b);
    double operator()(mc::point p) const override;
};


class SoftUnionSDF : public BaseSDF {
public:
    const mc::SDF* a;
    const mc::SDF* b;
    double k;

    SoftUnionSDF(const mc::SDF& a, const mc::SDF& b, double k);
    double operator()(mc::point p) const override;
};


class SoftUnionNSDF : public BaseSDF {
public:
    std::vector<const mc::SDF*> children;
    double k;

    explicit SoftUnionNSDF(double k);
    void add(const mc::SDF& sdf);
    double operator()(mc::point p) const override;
};


class TwistYSDF : public BaseSDF {
public:
    const mc::SDF* child;
    double angle;

    TwistYSDF(const mc::SDF& child, double angle);
    double operator()(mc::point p) const override;
};


class RotateYSDF : public BaseSDF {
public:
    const mc::SDF* child;
    double angle;

    RotateYSDF(const mc::SDF& child, double angle);
    double operator()(mc::point p) const override;
};