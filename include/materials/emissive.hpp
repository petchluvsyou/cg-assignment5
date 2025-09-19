#ifndef __EMISSIVE_HPP__
#define __EMISSIVE_HPP__

#include <materials/base.hpp>

class emissive : public material {
public:
    color emit_color;
    emissive(const color& c) : emit_color(c) {}
    bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override {
        return false;
    }
    color emitted() const { return emit_color; }
};

#endif
