#ifndef __PLANE_HPP__
#define __PLANE_HPP__

#include <objects/hittable.hpp>
#include <materials/base.hpp>

class plane : public hittable {
public:
    point3 point; // A point on the plane
    vec3 normal;  // Plane normal
    std::shared_ptr<material> mat;
    plane(point3 p, vec3 n, std::shared_ptr<material> m) : point(p), normal(unit_vector(n)), mat(m) {}
    bool hit(const ray& r, interval ray_interval, hit_record& rec) const override;
};

#endif
