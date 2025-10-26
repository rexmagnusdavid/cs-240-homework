/*
 * Homework 4
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw4.h"

#include <math.h>

#define MAX_MANDELBROT (255)

/*
 * Adds the corresponding fields of two complex variables together and
 * returns a complex value that represents the sum.
 */

complex_t add_complex(complex_t complex_num_1, complex_t complex_num_2) {
  complex_t result = {complex_num_1.x + complex_num_2.x,
      complex_num_1.y + complex_num_2.y};
  return result;
} /* add_complex() */

/*
 * Returns the negative form of the argument.
 */

complex_t neg_complex(complex_t complex_num) {
  complex_t result = {complex_num.x * -1.0,
      complex_num.y * -1.0};
  return result;
} /* neg_complex() */

/*
 * Substracts the corresponding fields of two complex variables together and
 * returns a complex value that represents the difference.
 */

complex_t sub_complex(complex_t complex_num_1, complex_t complex_num_2) {
  complex_t neg_complex_num_2 = neg_complex(complex_num_2);
  complex_t result = add_complex(complex_num_1,
      neg_complex_num_2);
  return result;
} /* sub_complex() */

/*
 * Return the dot product (aka the scalar product or inner product) of the
 * complex arguments. This is the sum of the products of the
 * corresponding terms.
 */

double dot_complex(complex_t complex_num_1, complex_t complex_num_2) {
  return complex_num_1.x * complex_num_2.x +
      complex_num_1.y * complex_num_2.y;
} /* dot_complex() */

/*
 * Returns the reciprocal of the argument. I.e., 1 argument. The complex
 * reciprocal is determined by dividing each of its components by the square
 * of the magnitude of the complex number and negating the imaginary part.
 */

complex_t inv_complex(complex_t complex_num) {
  complex_t result = {complex_num.x / dot_complex(complex_num, complex_num),
      complex_num.y * -1.0 / dot_complex(complex_num, complex_num)};
  return result;
} /* inv_complex() */

/*
 * Returns the complex product of the two complex arguments
 * Given two complex numbers: x1 + y1 ∗ i and x2 + y2 ∗ i, the complex
 * product is given by: (x1 ∗ x2–y1 ∗ y2) + (x1 ∗ y2 + y1 ∗ x2) ∗ i
 */

complex_t mul_complex(complex_t complex_num_1, complex_t complex_num_2) {
  complex_t result = {complex_num_1.x * complex_num_2.x -
      complex_num_1.y * complex_num_2.y,
      complex_num_1.x * complex_num_2.y +
      complex_num_1.y * complex_num_2.x};
  return result;
} /* mul_complex() */

/*
 * Returns the complex division of the first argument by the second.
 */

complex_t div_complex(complex_t complex_num_1, complex_t complex_num_2) {
  complex_t result = mul_complex(complex_num_1, inv_complex(complex_num_2));
  return result;
} /* div_complex() */

/*
 * Computes the complex exponential function en where the argument is complex.
 */

complex_t exp_complex(complex_t complex_num) {
  complex_t result = {exp(complex_num.x) * cos(complex_num.y),
      exp(complex_num.x) * sin(complex_num.y)};
  return result;
} /* exp_complex() */

/*
 * Initializes a temporary variable and then computes the operation:
 * Z = Z2 + C Over and over until the absolute magnitude of Z is at least 2.0.
 */

int mandelbrot(complex_t complex_num) {
  complex_t z = {0.0, 0.0};
  int counts = 0;
  while (dot_complex(z, z) < 4.0) {
    counts++;
    z = add_complex(mul_complex(z, z), complex_num);
    if (counts < MAX_MANDELBROT) {
      continue;
    }
    return MAX_MANDELBROT;
  }
  return counts;
} /* mandelbrot() */
