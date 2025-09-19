#ifndef __DIELECTRIC_HPP__
#define __DIELECTRIC_HPP__

#include <materials/base.hpp>

class dielectric : public material {
public:
    double ir; // Index of Refraction
    dielectric(double index_of_refraction) : ir(index_of_refraction) {}
    bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override;
};

#endif
