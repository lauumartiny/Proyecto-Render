#ifndef UTILS_HPP
#define UTILS_HPP

#include <random>

namespace render {

  // simple utility function to generate a random double-precision
  // floating-point number in the range [0.0, 1.0).
  inline double random_double() {
    static std::uniform_real_distribution<double> distribution(0.0, 1.0);
    static std::mt19937_64 generator;
    return distribution(generator);
  }

}  // namespace render

#endif
