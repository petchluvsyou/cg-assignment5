#include <shapes/aabb.hpp>
#include <iostream>
#include <memory>

#include <objects/camera.hpp>
#include <objects/color.hpp>
#include <objects/hittable.hpp>

#include <shapes/sphere.hpp>


#include <materials/lambertian.hpp>
#include <materials/metal.hpp>
#include <materials/dielectric.hpp>
#include <materials/emissive.hpp>

#include <shapes/plane.hpp>

signed main() {

  hittable_list world;
  auto material_box = std::make_shared<lambertian>(color(0.1, 0.8, 0.3));
  world.add(std::make_shared<aabb>(point3(-1.5, -0.5, -1.5), point3(-0.5, 0.5, -0.5), material_box));


  auto material_ground = std::make_shared<lambertian>(color(0.11, 0.14, 0.22));
  auto material_center = std::make_shared<lambertian>(color(0.9, 0.1, 0.1));
  auto material_side = std::make_shared<metal>(color(1.0, 1.0, 1.0), 0.0);
  auto material_glass = std::make_shared<dielectric>(1.5);
  auto material_light = std::make_shared<emissive>(color(4.0, 4.0, 2.0));

  // Add spheres
  world.add(std::make_shared<sphere>(point3(0, 0, -1), 0.5, material_center));
  world.add(std::make_shared<sphere>(point3(1, 0, -1), 0.5, material_side));
  world.add(std::make_shared<sphere>(point3(-1, 0, -1), 0.5, material_side));
  world.add(std::make_shared<sphere>(point3(0, 0.5, -1), 0.5, material_glass));
  // Glowing sphere as light source
  world.add(std::make_shared<sphere>(point3(0, 3, -1), 1.0, material_light));

  // Checkerboard ground plane
  for (int x = -10; x <= 10; ++x) {
    for (int z = -10; z <= 10; ++z) {
      color c = ((x + z) % 2 == 0) ? color(0.2, 0.2, 0.7) : color(0.7, 0.7, 0.2);
      auto mat = std::make_shared<lambertian>(c);
      world.add(std::make_shared<plane>(point3(x, -0.5, z), vec3(0, 1, 0), mat));
    }
  }

  camera cam("./images/out.ppm");

  // adjust camera parameters here
  cam.aspect_ratio = 16.0 / 9.0;
  cam.image_width = 3024;
  cam.max_depth = 5;

  cam.render(world);

  std::cout << "\nImage rendered to ./images/out.ppm" << std::endl;
  
  return 0;
}