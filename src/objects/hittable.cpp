#include <memory>

#include <objects/hittable.hpp>
#include <objects/hit_record.hpp>

// hittable_list method definitions
hittable_list::hittable_list(std::shared_ptr<hittable> object) {
  add(object);
}

void hittable_list::clear() {
  objects.clear();
}

void hittable_list::add(std::shared_ptr<hittable> object) {
  objects.emplace_back(object);
}

bool hittable_list::hit(const ray& r, interval ray_interval, hit_record& rec) const {
  hit_record temp_record;
  bool hit_something = false;
  double closest_position = ray_interval.max;

  for (const auto& object : objects) {
    // Check if the ray hits the object, and update the hit record accordingly
    if (object->hit(r, ray_interval, temp_record)) {
      hit_something = true;
      if (temp_record.t < closest_position) {
        closest_position = temp_record.t;
        rec = temp_record;
      }
    }
  }

  return hit_something;
}