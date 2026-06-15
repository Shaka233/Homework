#include "serializer.hpp"
#include "sdf.hpp"
#include <stdexcept>
#include <string>
#include <vector>


void SDFSerializer::serialize(const mc::SDF& sdf, std::ostream& out) const {

    //shapes

    if (const SphereSDF* s = dynamic_cast<const SphereSDF*>(&sdf)) {
        out << "SPHERE "
            << s->radius      << " "
            << s->position.x  << " "
            << s->position.y  << " "
            << s->position.z  << "\n";
        return;
    }

    if (const BoxSDF* b = dynamic_cast<const BoxSDF*>(&sdf)) {
        out << "BOX "
            << b->dims.x      << " "
            << b->dims.y      << " "
            << b->dims.z      << " "
            << b->position.x  << " "
            << b->position.y  << " "
            << b->position.z  << "\n";
        return;
    }

    if (const TorusSDF* t = dynamic_cast<const TorusSDF*>(&sdf)) {
        out << "TORUS "
            << t->r1          << " "
            << t->r2          << " "
            << t->position.x  << " "
            << t->position.y  << " "
            << t->position.z  << "\n";
        return;
    }

    //functions

    if (const UnionSDF* u = dynamic_cast<const UnionSDF*>(&sdf)) {

        out << "UNION\n";
        serialize(*u->a, out);
        serialize(*u->b, out);

        return;
    }

    if (const IntersectionSDF* i = dynamic_cast<const IntersectionSDF*>(&sdf)) {

        out << "INTERSECTION\n";
        serialize(*i->a, out);
        serialize(*i->b, out);

        return;
    }

    if (const DifferenceSDF* d = dynamic_cast<const DifferenceSDF*>(&sdf)) {

        out << "DIFFERENCE\n";
        serialize(*d->a, out);
        serialize(*d->b, out);

        return;
    }

    if (const SoftUnionSDF* su = dynamic_cast<const SoftUnionSDF*>(&sdf)) {

        out << "SOFT_UNION " << su->k << "\n";
        serialize(*su->a, out);
        serialize(*su->b, out);

        return;
    }

    if (const SoftUnionNSDF* sun = dynamic_cast<const SoftUnionNSDF*>(&sdf)) {

        out << "SOFT_UNION_N " << sun->k << " " << sun->children.size() << "\n";

        for (const mc::SDF* child : sun->children)
            serialize(*child, out);

        return;
    }

    if (const TwistYSDF* tw = dynamic_cast<const TwistYSDF*>(&sdf)) {

        out << "TWIST_Y " << tw->angle << "\n";
        serialize(*tw->child, out);

        return;
    }

    if (const RotateYSDF* r = dynamic_cast<const RotateYSDF*>(&sdf)) {

        out << "ROTATE_Y " << r->angle << "\n";
        serialize(*r->child, out);

        return;
    }

    throw std::runtime_error("SDFSerializer::serialize: unknown SDF type");
}



mc::SDF* SDFSerializer::deserialize(std::istream& in) const {
    
    std::string type;
    if (!(in >> type))
        throw std::runtime_error("SDFSerializer::deserialize: unexpected end of stream");

    //shapes

    if (type == "SPHERE") {
        double radius, px, py, pz;
        in >> radius >> px >> py >> pz;

        SphereSDF* s = new SphereSDF(radius);
        s->position = {px, py, pz};

        return s;
    }

    if (type == "BOX") {
        double dx, dy, dz, px, py, pz;
        in >> dx >> dy >> dz >> px >> py >> pz;

        BoxSDF* b = new BoxSDF({dx, dy, dz});
        b->position = {px, py, pz};

        return b;
    }

    if (type == "TORUS") {
        double r1, r2, px, py, pz;
        in >> r1 >> r2 >> px >> py >> pz;

        TorusSDF* t = new TorusSDF(r1, r2);
        t->position = {px, py, pz};

        return t;
    }

    // functions

    if (type == "UNION") {
        mc::SDF* a = deserialize(in);
        mc::SDF* b = deserialize(in);

        return new UnionSDF(*a, *b);
    }

    if (type == "INTERSECTION") {
        mc::SDF* a = deserialize(in);
        mc::SDF* b = deserialize(in);

        return new IntersectionSDF(*a, *b);
    }

    if (type == "DIFFERENCE") {
        mc::SDF* a = deserialize(in);
        mc::SDF* b = deserialize(in);

        return new DifferenceSDF(*a, *b);
    }

    if (type == "SOFT_UNION") {
        double k;
        in >> k;
        mc::SDF* a = deserialize(in);
        mc::SDF* b = deserialize(in);

        return new SoftUnionSDF(*a, *b, k);
    }

    if (type == "SOFT_UNION_N") {
        double k;
        size_t count;
        in >> k >> count;

        SoftUnionNSDF* sun = new SoftUnionNSDF(k);
        for (size_t i = 0; i < count; ++i)
            sun->add(*deserialize(in));

        return sun;
    }

    if (type == "TWIST_Y") {
        double angle;
        in >> angle;

        return new TwistYSDF(*deserialize(in), angle);
    }

    if (type == "ROTATE_Y") {
        double angle;
        in >> angle;

        return new RotateYSDF(*deserialize(in), angle);
    }

    throw std::runtime_error(std::string("SDFSerializer::deserialize: unknown type '") + type + "'");
}