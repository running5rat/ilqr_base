#pragma once
#include "ads_common/math/linear_interpolation.h"
#include "global_config.h"
#include "include/utils.h"
#include "scenario.h"

#include <Eigen/Core>
#include <algorithm>
#include <array>
#include <cmath>
// #include <chrono>
// #include <climits>
// #include <cmath>
// #include <filesystem>
// #include <memory>
// #include <numeric>
#include <queue>
// #include <random>
// #include <string>
// #include <tuple>
// #include <unordered_set>
// #include <vector>

namespace slt_plan {
using utils::ReferencePoint;
using namespace std;

class Node {
  public:
    Node() = default;
    Node(std::shared_ptr<DiscreteState> pos_in) : pos_(pos_in) {};
    Node(const Node& node_in) {
        pos_ = node_in.pos();
        // double f_;
        h_ = node_in.h();
        g_ = node_in.g();
        parrent_ptr_ = node_in.parrent_ptr();
    }
    void setG(const double g) { g_ = g; };
    void setH(const double h) { h_ = h; };
    double f() const { return g_ + h_; };
    double g() const { return g_; };
    double h() const { return h_; };

    bool operator==(const Node& node_in) const {
        return this->pos()->x() == node_in.pos()->x() && this->pos()->y() == node_in.pos()->y() &&
               this->pos()->heading() ==
                   node_in.pos()->heading() &&  // this->pos()->vx() == node_in.pos()->vx() && \
                                                // this->pos()->vy() == node_in.pos()->vy();
               this->pos()->vnorm() == node_in.pos()->vnorm();
    }
    Node* parrent_ptr() const { return parrent_ptr_; };
    void setParrentPtr(Node* parrent_ptr_in) { parrent_ptr_ = parrent_ptr_in; }
    std::shared_ptr<DiscreteState> pos() const { return pos_; };

  private:
    std::shared_ptr<DiscreteState> pos_;
    // double f_;
    double h_;
    double g_;
    Node* parrent_ptr_ = nullptr;
};
struct CmpNode {
    bool operator()(const std::shared_ptr<Node>& n1, const std::shared_ptr<Node>& n2) {
        return n1->f() < n2->f();
    }
};

class SLTPlanner {
  public:
    SLTPlanner() = default;
    explicit SLTPlanner(const GlobalConfig* const config) {};
    // SLTPlanner(std::shared_ptr<Scenario> scenario_in) : scenario_(scenario_in) {};
    virtual void init(double x_range_in = 100, double y_range_in = 8,
                      double z_range_in = 3.14159265358979323846, int vx_range_in = 30) = 0;
    virtual ~SLTPlanner() = default;
    virtual void planLoop() = 0;
    // virtual bool checkNodeCollision(Node test_node) = 0;
    // inline std::shared_ptr<Scenario> scenario() { return scenario_; };
    virtual inline double collision_debug_success() = 0;
    virtual inline double collision_debug_failure() = 0;
    // bool collisionCheck(std::array<double, 2> pos1,std::array<double, 2>pos2);
  protected:
    // std::shared_ptr<Scenario> scenario_;
    static constexpr double t_resolution = 0.5;
};

class HybridAStarSLTPlanner : public SLTPlanner {
  public:
    explicit HybridAStarSLTPlanner(const GlobalConfig* const config) {};
    // HybridAStarSLTPlanner()=default;
    ~HybridAStarSLTPlanner() override = default;
    // HybridAStarSLTPlanner(std::shared_ptr<Scenario> scenario_ptr) { scenario_ = scenario_ptr; }
    void init(double x_range_in = 100, double y_range_in = 8,
              double heading_range_in = 3.14159265358979323846, int vx_range_in = 30) override;
    void determineTargetPt();
    void calculateHMap();
    void constructHash(long long x_range_in, long long y_range_in, long long heading_range_in,
                       long long vx_range_in);
    bool checkNodeCollision(Node test_node);
    void searchLoop();
    void planLoop() override;
    vector<Node> getNearestNode(Node& temp_node, vector<double>& ds);
    bool syspendCondition(const Node& cur_node, const Node& tgt_node) const;
    inline Pose Node2Pose(const Node& a) {
        return {a.pos()->x(), a.pos()->y(), a.pos()->heading()};
    }
    inline std::priority_queue<std::shared_ptr<Node>, std::vector<std::shared_ptr<Node>>, CmpNode>&
    pri_que() {
        return pri_que_;
    };

    inline double collision_debug_success() override { return collision_debug_success_; }
    inline double collision_debug_failure() override { return collision_debug_failure_; }
    // utility
    DiscreteState c2d(double x_c, double y_c, double heading_c, double vnorm_c, double t_c) {
        return DiscreteState(std::round((x_c - x_min_) / x_resolution_),
                             std::round((y_c - y_min_) / y_resolution_), 0,
                             std::round((heading_c - heading_min_) / heading_resolution_),
                             std::round((vnorm_c - v_norm_min) / v_norm_resolution_),
                             std::round(t_c / t_resolution));
    };

    struct NodeHash {
        NodeHash(long long x_range_in, long long y_range_in, long long heading_range_in,
                 long long vnorm_range_in)
            : x_range(x_range_in),
              y_range(y_range_in),
              heading_range(heading_range_in),
              vnorm_range(vnorm_range_in) {};
        long long x_range, y_range, heading_range, vnorm_range;
        // template<class T1, class T2, class T3>
        std::size_t operator()(const Node& state) const {
            // AINFO<<"init x is: "<<state.pos()->x();
            // AINFO<<"init y is: "<<state.pos()->y();
            // AINFO<<"init heading is: "<<state.pos()->heading();
            // AINFO<<"x_range is: "<<x_range;
            // AINFO<<"y_range is: "<<y_range;
            return state.pos()->x() +
                   x_range * (state.pos()->y() +
                              y_range * (state.pos()->heading() +
                                         heading_range * (state.pos()->vnorm() +
                                                          vnorm_range * state.pos()->t())));
        }
    };

    struct NodeEqual {
        bool operator()(const Node& a, const Node& b) const {
            return a.pos()->x() == b.pos()->x() && a.pos()->y() == b.pos()->y() &&
                   a.pos()->heading() == b.pos()->heading() &&
                   a.pos()->vnorm() == b.pos()->vnorm() &&  // a.pos()->vy() == b.pos()->vy() &&
                   a.pos()->t() == b.pos()->t();
        }
    };

  private:
    // std::unordered_set<> pro
    std::priority_queue<std::shared_ptr<Node>, std::vector<std::shared_ptr<Node>>, CmpNode>
        pri_que_;
    // vector<Eigen::MatrixXd> cost_map_;
    vector<Eigen::MatrixXd> heu_map_;
    double t_range_;
    Node target_node_;
    double collision_debug_success_ = 0., collision_debug_failure_ = 0.;
    // double x_range_in = 100, y_range_in = 8, heading_range_in = 3.14159265358979323846;

    std::shared_ptr<std::unordered_set<Node, NodeHash, NodeEqual>> state_set_ptr;
    std::shared_ptr<std::unordered_set<Node, NodeHash, NodeEqual>> black_list;
    std::shared_ptr<NodeHash> hash_ptr;
    std::shared_ptr<NodeEqual> equal_ptr;

    // NOTE - scenario params
    static constexpr double x_min_ = 0;
    static constexpr double x_max_ = 100;
    static constexpr double x_resolution_ = 0.5;
    static constexpr int x_sample_num = (x_max_ - x_min_) / x_resolution_ + 1;

    static constexpr double y_min_ = -4;
    static constexpr double y_max_ = 4;
    static constexpr double y_resolution_ = 0.4;
    static constexpr int y_sample_num = (y_max_ - y_min_) / y_resolution_ + 1;

    static constexpr double heading_min_ = -3.14159265358979323846 / 2;
    static constexpr double heading_max_ = 3.14159265358979323846 / 2;
    static constexpr double heading_resolution_ = 0.1;
    static constexpr int heading_sample_num =
        (heading_max_ - heading_min_) / heading_resolution_ + 1;

    static constexpr double t_cost_weight = 1;
    static constexpr double s_cost_weight = 1;

    // NOTE - alg params
    static constexpr double collision_radius = 2;
    static constexpr double kappa_min = -0.2;
    static constexpr double kappa_max = 0.2;
    static constexpr double kappa_resolution_ = 0.04;
    static constexpr int kappa_sample_num = (kappa_max - kappa_min) / kappa_resolution_ + 1;

    // NOTE - mpss (assuming linear acc's oritation is same as heading's)
    static constexpr double a_heading_min = -4;
    static constexpr double a_heading_max = 2;
    static constexpr double a_heading_resolution_ = 0.06;
    static constexpr int a_heading_sample_num =
        (a_heading_max - a_heading_min) / a_heading_resolution_ + 1;

    // NOTE - mps (assuming linear vel's oritation is same as heading's)
    static constexpr double v_norm_max = 10;
    static constexpr double v_norm_min = 0;
    static constexpr double v_norm_resolution_ = 1;
    static constexpr double v_norm_sample_num = (v_norm_max - v_norm_min) / v_norm_resolution_ + 1;
};

enum class BoundType { UPPER, LOWER };
enum class SolveType { BARRIER, ALM };

enum class LQRSolveStatus {
    RUNNING,
    CONVERGED,
    BACKWARD_PASS_FAIL,
    FORWARD_PASS_FAIL,
    FORWARD_PASS_SMALL_STEP,
};

class RoutingLine {
  public:
    RoutingLine() {}
    RoutingLine(std::vector<double> _x, std::vector<double> _y, std::vector<double> _yaw)
        : x(_x), y(_y), yaw(_yaw) {}
    ~RoutingLine() {}

    RoutingLine subset(size_t start, size_t length);
    Eigen::Vector3d operator[](size_t index) const;

  public:
    size_t size;
    std::vector<double> x;
    std::vector<double> y;
    std::vector<double> yaw;
};

class CIlqrSLTPlanner : public SLTPlanner {
  public:
    CIlqrSLTPlanner() = delete;
    explicit CIlqrSLTPlanner(const GlobalConfig* const config);
    // CIlqrSLTPlanner(std::shared_ptr<Scenario> scenario_ptr) { scenario_ = scenario_ptr; }
    void init(double x_range_in = 100, double y_range_in = 8,
              double z_range_in = 3.14159265358979323846, int vx_range_in = 30) override {};
    ~CIlqrSLTPlanner() = default;
    // virtual bool checkNodeCollision(Node test_node) = 0;
    // inline std::shared_ptr<Scenario> scenario() { return scenario_; };
    inline double collision_debug_success() { return -1; };
    inline double collision_debug_failure() { return -1; };
    void planLoop() override;
    std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> solve(
        const Eigen::Vector4d& x0, const ReferenceLine& ref_waypoints, double ref_velo,
        const std::vector<std::vector<Pose>>& obs_preds, const Eigen::Vector2d& road_boaders);
    std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> get_init_traj(const Eigen::Vector4d x0);
    std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> get_init_traj_increment(
        const Eigen::Vector4d& x0);
    Eigen::MatrixX4d const_velo_prediction(const Eigen::Vector4d& x0, size_t steps, double dt,
                                           double wheelbase);
    std::tuple<Eigen::VectorXd, Eigen::MatrixXd> exp_barrier_derivative_and_Hessian(
        double c, Eigen::VectorXd c_dot, double q1, double q2);
    Eigen::Vector4d kinematic_propagate(const Eigen::Vector4d& cur_x, const Eigen::Vector2d& cur_u,
                                        double dt, double wheelbase,
                                        ReferencePoint ref_point = ReferencePoint::GravityCenter);
    double get_total_cost(const Eigen::MatrixX2d& u, const Eigen::MatrixX4d& x,
                          const ReferenceLine ref_waypoints, double ref_velo,
                          const std::vector<std::vector<Pose>>& obs_preds,
                          const Eigen::Vector2d& road_borders);
    Eigen::MatrixX3d get_ref_exact_points(const Eigen::MatrixX4d& x,
                                          const ReferenceLine& ref_waypoints);
    double exp_barrier(double c, double q1, double q2) { return q1 * exp(q2 * c); }
    double get_bound_constr(double variable, double bound, BoundType bound_type);
    Eigen::Vector2d get_obstacle_avoidance_constr(const Eigen::Vector4d& ego_state,
                                                  const Eigen::Vector3d& obs_state);
    Eigen::Vector2d get_contingency_avoidance_constr(const Eigen::Vector4d& ego_state,
                                                     const Eigen::Vector3d& obs_state,
                                                     Eigen::Vector2d obj_variance);
    Eigen::MatrixX4d dr_position_by_input(const Eigen::Vector4d& ego_state,
                                          const Eigen::Vector2d pred_u, double wheelbase,
                                          double t_resolution, size_t n_steps,
                                          const double pred_heading_min,
                                          const double pred_heading_max);
    Eigen::MatrixX2d get_variance(double pred_min_dec, double pred_max_acc, double pred_max_stl,
                                  double pred_min_stl, double pred_acc, double pred_stl,
                                  const Eigen::Vector4d& ego_state, double wheelbase,
                                  double t_resolution, Eigen::MatrixX4d& pred_traj);

    std::tuple<Eigen::Vector4d, Eigen::Vector4d> get_obstacle_avoidance_constr_derivatives(
        const Eigen::Vector4d& ego_state, const Eigen::Vector3d& obs_state);
    std::tuple<Eigen::Vector4d, Eigen::Vector4d>
    get_obstacle_contingency_avoidance_constr_derivatives(const Eigen::Vector4d& ego_state,
                                                          const Eigen::Vector3d& obs_state,
                                                          Eigen::Vector2d obs_variance,
                                                          Eigen::Vector2d obs_j_contingency_constr);

    std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d, double> iter_step(
        const Eigen::MatrixX2d& u, const Eigen::MatrixX4d& x, double lamb,
        const ReferenceLine& ref_waypoints, double ref_velo,
        const std::vector<std::vector<Pose>>& obs_preds, const Eigen::Vector2d& road_boaders,
        bool& effective_flag);
    std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d, Eigen::Vector2d> backward_pass(
        const Eigen::MatrixX2d& u, const Eigen::MatrixX4d& x, double lamb,
        const ReferenceLine& ref_waypoints, double ref_velo,
        const std::vector<std::vector<Pose>>& obs_preds, const Eigen::Vector2d& road_borders);
    std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> forward_pass(Eigen::MatrixX2d u,
                                                                Eigen::MatrixX4d x,
                                                                Eigen::MatrixX2d d,
                                                                Eigen::MatrixX4d K, double alpha);
    std::tuple<Eigen::MatrixX4d, Eigen::Vector4d> ParseObjInformation(
        const std::vector<Pose>& obs_preds) const;

  private:
    //  augmented lagrangian method settings
    double alm_rho;
    double alm_rho_init;
    double alm_gamma;
    double max_rho;
    double max_mu;
    Eigen::MatrixXd alm_mu;
    Eigen::MatrixXd alm_mu_next;

    // iteration-related settings
    uint32_t max_iter = 100;
    double init_lamb = 0;
    double lamb_decay = 0.5;
    double lamb_amplify = 2.0;
    double max_lamb = 1000.0;
    double convergence_threshold = 0.1;
    double accept_step_threshold = 0.5;
    double alpha_decay = 0.5;

    double average_backward_pass_time, average_forward_pass_time;
    bool use_last_solution, is_first_solve;
    double last_solve_J;
    double dt = 0.1;
    uint32_t nx;
    uint32_t nu;
    double wheelbase;
    LQRSolveStatus current_solve_status = LQRSolveStatus::RUNNING;
    ReferencePoint reference_point;

    Eigen::Matrix4d state_weight;
    Eigen::Matrix2d ctrl_weight;
    Eigen::MatrixX2d last_solve_u;
    Eigen::MatrixX4d last_solve_x;

    // ego vehicle-related settings
    // double wheelbase;
    double width;
    double length;
    double velo_max;
    double velo_min;
    double yaw_lim;
    double acc_max;
    double acc_min;
    double stl_lim;

    double state_exp_q1;
    double state_exp_q2;

    double obstacle_exp_q1;
    double obstacle_exp_q2;
    Eigen::Vector3d obs_attr;

    uint32_t N;  // horizon length
    Eigen::MatrixX2d l_u_barrier = Eigen::MatrixX2d::Zero(N, 2);
    Eigen::MatrixX4d l_x_barrier = Eigen::MatrixX4d::Zero(N + 1, 4);
    Eigen::MatrixX2d l_uu_barrier = Eigen::MatrixX2d::Zero(N * 2, 2);
    Eigen::MatrixX4d l_xx_barrier = Eigen::MatrixX4d::Zero((N + 1) * 4, 4);
    Eigen::MatrixX2d l_u_prime = Eigen::MatrixX2d::Zero(N, 2);
    Eigen::MatrixX4d l_x_prime = Eigen::MatrixX4d::Zero(N + 1, 4);
    SolveType solve_type = SolveType::BARRIER;

    Eigen::MatrixX4d dl_dx;
    Eigen::MatrixX2d dl_du;
    Eigen::MatrixX4d dl_dxx;
    Eigen::MatrixX2d dl_dxu;
    Eigen::MatrixX4d dl_dux;
    Eigen::MatrixX2d dl_duu;

    Eigen::MatrixX4d l_x;
    Eigen::MatrixX2d l_u;
    Eigen::MatrixX4d l_xx;
    Eigen::MatrixX2d l_xu;
    Eigen::MatrixX4d l_ux;
    Eigen::MatrixX2d l_uu;

    std::vector<Eigen::MatrixX2d> obj_variances;

    std::vector<std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d, double>> iter_history;
};

}  // namespace slt_plan