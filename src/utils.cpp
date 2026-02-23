#include "include/utils.h"

#include <fstream>

namespace utils {

std::tuple<Eigen::Matrix<double, 4, 2>, Eigen::Matrix<double, 4, 2>>
get_vehicle_front_and_rear_center_derivatives(double yaw, double wheelbase,
                                              ReferencePoint ref_point) {
    // NOTE - assuming opt variable is on rear axies.
    Eigen::Matrix<double, 4, 2> front_pnt_over_state;
    Eigen::Matrix<double, 4, 2> rear_pnt_over_state;
    front_pnt_over_state << 1, 0, 0, 1, 0, 0, 1 * wheelbase * (-sin(yaw)), 1 * wheelbase * cos(yaw);
    rear_pnt_over_state << 1, 0, 0, 1, 0, 0, -0 * wheelbase * (-sin(yaw)),
        -0 * wheelbase * cos(yaw);
    return std::make_tuple(front_pnt_over_state, rear_pnt_over_state);
}

std::tuple<Eigen::Vector2d, Eigen::Vector2d> get_vehicle_front_and_rear_centers(
    const Eigen::Vector4d& state, double wheelbase,
    ReferencePoint ref_point /* = ReferencePoint::GravityCenter */) {
    double yaw = state[3];
    Eigen::Vector2d front_pnt;
    Eigen::Vector2d rear_pnt;
    Eigen::Vector2d whba_vec = wheelbase * Eigen::Vector2d{cos(yaw), sin(yaw)};

    if (ref_point == ReferencePoint::RearCenter) {
        front_pnt = state.head(2) + whba_vec;
        rear_pnt = state.head(2);
    } else {
        front_pnt = state.head(2) + 0.5 * whba_vec;
        rear_pnt = state.head(2) - 0.5 * whba_vec;
    }

    return std::make_tuple(front_pnt, rear_pnt);
}
Eigen::Vector2d get_ellipsoid_obstacle_scales(const Eigen::Vector3d& obs_attr,
                                              double ego_pnt_radius /* = 0*/) {
    double a = 0.5 * obs_attr[1] + obs_attr[2] * 6 + ego_pnt_radius;
    double b = 0.5 * obs_attr[0] + obs_attr[2] + ego_pnt_radius;

    return Eigen::Vector2d{a, b};
}
double ellipsoid_safety_margin(const Eigen::Vector2d& pnt, const Eigen::Vector3d& obs_state,
                               const Eigen::Vector2d& ellipse_ab) {
    Eigen::Vector2d elp_center = obs_state.head(2);
    double theta = obs_state[2];
    Eigen::Vector2d diff = pnt - elp_center;
    Eigen::Matrix2d rotation_matrix;
    rotation_matrix << cos(theta), sin(theta), -sin(theta), cos(theta);
    Eigen::Vector2d pnt_std = rotation_matrix * diff;
    double result = 1 - (pow(pnt_std[0], 2) / pow(ellipse_ab[0], 2) +
                         pow(pnt_std[1], 2) / pow(ellipse_ab[1], 2));

    return result;
}
Eigen::Vector2d ellipsoid_safety_margin_derivatives(const Eigen::Vector2d& pnt,
                                                    const Eigen::Vector3d& obs_state,
                                                    const Eigen::Vector2d& ellipse_ab) {
    Eigen::Vector2d elp_center = obs_state.head(2);
    Eigen::Vector2d diff = pnt - elp_center;
    double theta = obs_state[2];
    Eigen::Matrix2d rotation_matrix;
    rotation_matrix << cos(theta), sin(theta), -sin(theta), cos(theta);
    /* NOTE
                                [-1/a^2       0]       [x_rot,
        f = 1-[x_rot, y_rot]*   [0       -1/b^2]*       y_rot]
        [x_rot, y_rot] = rot_matrix * [x, y]

        so,
        df_dx = df_dx_rot * dx_rot_dx
              =[-1/a^2      0 ]
               [0       -1/b^2]  *(-2)  *rot_matrix'


    */
    Eigen::Vector2d pnt_std = rotation_matrix * diff;
    Eigen::Vector2d res_over_pnt_std = {-2 / ellipse_ab[0] / ellipse_ab[0],
                                        -2 / ellipse_ab[1] / ellipse_ab[1]};
    return Eigen::Vector2d(rotation_matrix.transpose() * res_over_pnt_std);
}

double get_contigency_avoidance_margin(const Eigen::Vector2d center_coordinate,
                                       const Eigen::Vector3d& obs_state,
                                       const Eigen::Vector2d obj_variance) {
    Eigen::Vector2d elp_center = obs_state.head(2);
    double theta = obs_state[2];
    Eigen::Vector2d diff = center_coordinate - elp_center;
    Eigen::Matrix2d rotation_matrix;
    rotation_matrix << cos(theta), sin(theta), -sin(theta), cos(theta);
    Eigen::Vector2d pnt_std = rotation_matrix * diff;
    return (1.0 / (sqrt(2.0 * M_PI) * obj_variance[0]) *
            exp(-(pnt_std[0] - obs_state[0]) * (pnt_std[0] - obs_state[0]) /
                (2 * obj_variance[0] * obj_variance[0])) *
            1.0 / (sqrt(2 * M_PI) * obj_variance[1]) *
            exp(-(pnt_std[1] - obs_state[1]) * (pnt_std[1] - obs_state[1]) /
                (2 * obj_variance[1] * obj_variance[1])));
}
Eigen::Vector2d get_obstacle_contingency_avoidance_constr_derivatives() {
    return Eigen::Vector2d::Zero();
}

}  // namespace utils
