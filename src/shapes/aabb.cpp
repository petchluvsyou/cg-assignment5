#include <shapes/aabb.hpp>
#include <objects/ray.hpp>
#include <objects/hit_record.hpp>
#include <algorithm>

bool aabb::hit(const ray& r, interval ray_interval, hit_record& rec) const {
    double tmin = ray_interval.min, tmax = ray_interval.max;
    for (int a = 0; a < 3; ++a) {
        double invD = 1.0 / r.direction()[a];
        double t0 = (min_corner[a] - r.origin()[a]) * invD;
        double t1 = (max_corner[a] - r.origin()[a]) * invD;
        if (invD < 0.0) std::swap(t0, t1);
        tmin = std::max(t0, tmin);
        tmax = std::min(t1, tmax);
        if (tmax <= tmin) return false;
    }
    rec.t = tmin;
    rec.p = r.at(rec.t);
    // Find which face was hit
    for (int a = 0; a < 3; ++a) {
        if (fabs(rec.p[a] - min_corner[a]) < 1e-4) {
            vec3 n(0,0,0); n[a] = -1; rec.set_face_normal(r, n); break;
        }
        if (fabs(rec.p[a] - max_corner[a]) < 1e-4) {
            vec3 n(0,0,0); n[a] = 1; rec.set_face_normal(r, n); break;
        }
    }
    rec.mat = mat;
    return true;
}
