#include <cmath>

#include <objects/interval.hpp>
#include <objects/color.hpp>
#include <objects/vec3.hpp>

// color utility function definitions
double linear_to_gamma(double linear) {
  if(linear > 0) {
    return std::sqrt(linear);
  }
  return 0;
}

color get_color_byte(color c) {
  // Convert color from linear space to gamma space, clamp, and scale to 0-255
  double r = linear_to_gamma(c.x());
  double g = linear_to_gamma(c.y());
  double b = linear_to_gamma(c.z());
  r = (r < 0.0) ? 0.0 : (r > 0.999 ? 0.999 : r);
  g = (g < 0.0) ? 0.0 : (g > 0.999 ? 0.999 : g);
  b = (b < 0.0) ? 0.0 : (b > 0.999 ? 0.999 : b);
  int ir = static_cast<int>(256 * r);
  int ig = static_cast<int>(256 * g);
  int ib = static_cast<int>(256 * b);
  return color(ir, ig, ib);
}