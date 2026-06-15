#pragma once
#include "marching_cubes.hpp"
#include <iostream>


class OStreamWriter : public mc::Writer {
public:
    explicit OStreamWriter(std::ostream& out);
    int operator()(const char* data, size_t length) override;

private:
    std::ostream& out;
};


class Mesh {
public:
    Mesh(const mc::SDF& sdf, int nx, int ny, int nz, mc::aabb box);

    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    Mesh& write_to_gltf(const char* filename);
    Mesh& write_to_gltf(std::ostream& out);

private:
    mc::Mesh mesh;
};