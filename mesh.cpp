#include "mesh.hpp"
#include <fstream>
#include <stdexcept>


OStreamWriter::OStreamWriter(std::ostream& out) : out(out) {}

int OStreamWriter::operator()(const char* data, size_t length) {

    out.write(data, length);

    return out.good() ? 0 : 1;
}


Mesh::Mesh(const mc::SDF& sdf, int nx, int ny, int nz, mc::aabb box) : mesh(mc::MESH_NONE) {

    int rc = mc::mesh_from_sdf(sdf, nx, ny, nz, box, &mesh);

    if (rc != MC_OK)
        throw std::runtime_error("mesh_from_sdf failed");

}

Mesh::~Mesh() {

    if (mesh != mc::MESH_NONE)
        mc::mesh_destroy(&mesh);

}

Mesh::Mesh(Mesh&& other) noexcept : mesh(other.mesh) {
    other.mesh = mc::MESH_NONE;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {

        if (mesh != mc::MESH_NONE)
            mc::mesh_destroy(&mesh);

        mesh = other.mesh;
        other.mesh = mc::MESH_NONE;
    }

    return *this;
}

Mesh& Mesh::write_to_gltf(const char* filename) {

    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error(std::string("Cannot open file: ") + filename);

    OStreamWriter writer(file);
    int rc = mc::mesh_write_to_gltf(&mesh, writer);
    if (rc != MC_OK)
        throw std::runtime_error("mesh_write_to_gltf failed");

    return *this;
}

Mesh& Mesh::write_to_gltf(std::ostream& out) {
    
    OStreamWriter writer(out);
    int rc = mc::mesh_write_to_gltf(&mesh, writer);
    if (rc != MC_OK)
        throw std::runtime_error("mesh_write_to_gltf failed");

    return *this;
}