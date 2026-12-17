#ifndef CG_H
#define CG_H

#include <cstdlib>
#include <vector>

namespace cg {

struct point_2 {
    double x;
    double y;

    point_2(double X, double Y) {
        x = X;
        y = Y;
    }

    point_2() {
        x = 0;
        y = 0;
    }

    point_2 operator+(const point_2& other) const {
        return {x + other.x, y + other.y};
    }

    point_2 operator-(const point_2& other) const {
        return {x - other.x, y - other.y};
    }

    double operator*(const point_2& other) const {
        return x * other.x + y * other.y;
    }

    point_2 operator/(double d) const {
        return {x / d, y / d};
    }
};

using simple_polygon_2 = std::vector<point_2>;
using points_array = std::vector<point_2>;

using polygon_tangents_2 = std::pair<point_2, point_2>;

struct index_3 {
    size_t i0;
    size_t i1;
    size_t i2;
};


using triangulation_2 = std::vector<index_3>;

double pseudoscalar(point_2 a, point_2 b);

enum class Orientation {
    left,
    right,
    collinear
};

Orientation orientation(point_2 a, point_2 b, point_2 c);

bool is_convex(simple_polygon_2 const& poly);

simple_polygon_2 generate_convex_polygon(int n);
simple_polygon_2 generate_star_polygon(int n);
points_array generate_points(int n);
simple_polygon_2 generate_monotone_polygon(int n);

bool point_in_simple_polygon(simple_polygon_2& poly, point_2 z);
bool point_in_star_polygon(simple_polygon_2& poly, point_2 z, point_2 kernel_point);
bool point_in_convex_polygon(simple_polygon_2& poly, point_2 z);

bool point_in_convex_polygon_2(simple_polygon_2& poly, point_2 z);
polygon_tangents_2 find_tangetnts_brute_force(simple_polygon_2& poly, point_2 z);
polygon_tangents_2 find_tangetnts_optimal(simple_polygon_2& poly, point_2 z);


simple_polygon_2 convex_hull_graham(points_array const &points);
simple_polygon_2 preparata_hong(points_array& points);
simple_polygon_2 prh_rec(points_array& points, int start, int end);
simple_polygon_2 merge_points(simple_polygon_2 left, simple_polygon_2 right);

triangulation_2 ear_clipping(simple_polygon_2 const &poly);
simple_polygon_2 read_from_file();
triangulation_2 mtn_poly(simple_polygon_2 const &poly);



}


#endif
