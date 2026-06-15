#include <iostream>
#include <fstream>
#include <sstream>

#include "sdf.hpp"
#include "mesh.hpp"
#include "serializer.hpp"

int main() {
    mc::aabb box{{-2, -2, -2}, {2, 2, 2}};
    const int RES = 60;

    {
        BoxSDF b(mc::point{.7, .7, .7});

        SphereSDF s1(0.5);
        s1.position = {-0.4, -0.4, -0.4};

        SphereSDF s2(0.5);
        s2.position = {0.4, 0.4, 0.4};

        UnionSDF     u1(s1, b);
        SoftUnionSDF u2(s1, b, 0.1);

        SoftUnionNSDF u3(0.1);
        u3.add(s1);
        u3.add(b);
        u3.add(s2);

        Mesh(u1, RES, RES, RES, box).write_to_gltf("u1.glb");
        Mesh(u2, RES, RES, RES, box).write_to_gltf("u2.glb");
        Mesh(u3, RES, RES, RES, box).write_to_gltf("u3.glb");

        std::cout << "Written: u1.glb, u2.glb, u3.glb\n";
    }


    {
        TorusSDF   torus(1.5, 0.2);
        RotateYSDF rotated_torus(torus, 3.14159265358979 / 2.0);
        SoftUnionSDF torus_union(torus, rotated_torus, 0.01);
        TwistYSDF  twisted_torus(torus_union, 1.5);
        SoftUnionSDF cage(twisted_torus, torus, 0.1);

        Mesh(torus,         RES, RES, RES, box).write_to_gltf("torus.glb");
        Mesh(torus_union,   RES, RES, RES, box).write_to_gltf("two_torus.glb");
        Mesh(twisted_torus, RES, RES, RES, box).write_to_gltf("twisted_torus.glb");
        Mesh(cage,          RES, RES, RES, box).write_to_gltf("cage.glb");

        std::cout << "Written: torus.glb, two_torus.glb, twisted_torus.glb, cage.glb\n";
    }

   
    {
        SDFSerializer ser;

        SphereSDF s(0.4);
        s.position = {0.0, 0.2, 0.0};
        BoxSDF b(mc::point{0.6, 0.6, 0.6});
        SoftUnionSDF u(s, b, 0.05);

        std::ostringstream oss;
        ser.serialize(u, oss);
        std::cout << "\nSerialized:\n" << oss.str();

        std::istringstream iss(oss.str());
        mc::SDF* root = ser.deserialize(iss);

        Mesh(*root, RES, RES, RES, box).write_to_gltf("deserialized.glb");
        std::cout << "Written: deserialized.glb\n";

        delete root;
    }

    return 0;
}