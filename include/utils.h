#pragma once
#include <Eigen/Core>
#include <algorithm>
#include <chrono>
#include <climits>
#include <cmath>
#include <filesystem>
#include <numeric>
#include <random>
#include <string>
#include <vector>
namespace utils {
enum class ReferencePoint { RearCenter, GravityCenter };
constexpr double EPS = 1e-5;

std::tuple<Eigen::Vector2d, Eigen::Vector2d> get_vehicle_front_and_rear_centers(
    const Eigen::Vector4d& state, double wheelbase,
    ReferencePoint ref_point = ReferencePoint::GravityCenter);
std::tuple<Eigen::Matrix<double, 4, 2>, Eigen::Matrix<double, 4, 2>>
get_vehicle_front_and_rear_center_derivatives(
    double yaw, double wheelbase, ReferencePoint ref_point = ReferencePoint::GravityCenter);
Eigen::Vector2d get_ellipsoid_obstacle_scales(const Eigen::Vector3d& obs_attr,
                                              double ego_pnt_radius = 0);
double ellipsoid_safety_margin(const Eigen::Vector2d& pnt, const Eigen::Vector3d& obs_state,
                               const Eigen::Vector2d& ellipse_ab);
Eigen::Vector2d ellipsoid_safety_margin_derivatives(const Eigen::Vector2d& pnt,
                                                    const Eigen::Vector3d& obs_state,
                                                    const Eigen::Vector2d& ellipse_ab);
double get_contingency_avoidance_margin(const Eigen::Vector2d center_coordinate,
                                        const Eigen::Vector3d& obs_state,
                                        const Eigen::Vector2d obj_variance);
template <typename T>
int sign(T val) {
    if (val < 0) return -1;

    return 1;
}

class TicToc {
  public:
    TicToc(void) { tic(); }

    void tic(void) { start = std::chrono::system_clock::now(); }

    double toc(void) {
        end = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed_seconds = end - start;
        return elapsed_seconds.count();
    }

  private:
    std::chrono::time_point<std::chrono::system_clock> start, end;
};

}  // namespace utils
