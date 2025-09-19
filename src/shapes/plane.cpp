#include <shapes/plane.hpp>
#include <objects/ray.hpp>
#include <objects/hit_record.hpp>

bool plane::hit(const ray& r, interval ray_interval, hit_record& rec) const {
    double denom = dot(normal, r.direction());
    if (fabs(denom) < 1e-8) return false; // Parallel
    double t = dot(point - r.origin(), normal) / denom;
    if (!ray_interval.surrounds(t)) return false;
    rec.t = t;
    rec.p = r.at(t);
    rec.set_face_normal(r, normal);
    rec.mat = mat;
    return true;
}
