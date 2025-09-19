#ifndef __AABB_HPP__
#define __AABB_HPP__

#include <objects/hittable.hpp>
#include <materials/base.hpp>

class aabb : public hittable {
public:
    point3 min_corner, max_corner;
    std::shared_ptr<material> mat;
    aabb(point3 minc, point3 maxc, std::shared_ptr<material> m) : min_corner(minc), max_corner(maxc), mat(m) {}
    bool hit(const ray& r, interval ray_interval, hit_record& rec) const override;
};

#endif
