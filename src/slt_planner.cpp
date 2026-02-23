#include "ads_common/math/math_utils.h"
#include "include/slt_planner.h"
#include "iostream"
namespace slt_plan {

using utils::ReferencePoint;
// 类外定义 static constexpr 成员变量
constexpr double HybridAStarSLTPlanner::x_resolution_;
constexpr double HybridAStarSLTPlanner::y_resolution_;
constexpr double HybridAStarSLTPlanner::heading_resolution_;
constexpr double HybridAStarSLTPlanner::t_cost_weight;
constexpr double HybridAStarSLTPlanner::s_cost_weight;
constexpr int HybridAStarSLTPlanner::kappa_sample_num;
constexpr double HybridAStarSLTPlanner::kappa_min;
constexpr double HybridAStarSLTPlanner::kappa_max;
constexpr int HybridAStarSLTPlanner::a_heading_sample_num;
constexpr double HybridAStarSLTPlanner::a_heading_min;
constexpr double HybridAStarSLTPlanner::a_heading_max;
constexpr double HybridAStarSLTPlanner::collision_radius;

void HybridAStarSLTPlanner::init(double x_range_in, double y_range_in, double heading_range_in,
                                 int v_norm_sample_num) {
    // cost_map_.resize(1,2);
    target_node_ = Node(std::make_shared<DiscreteState>(
        std::round((10 - x_min_) / x_resolution_), std::round((0 - y_min_) / y_resolution_), 0,
        std::round((0 - heading_min_) / heading_resolution_),
        (10 - v_norm_min) / v_norm_resolution_, 0));
    calculateHMap();
    constructHash(std::floor((x_max_ - x_min_) / x_resolution_) + 1,
                  std::floor((y_max_ - y_min_) / y_resolution_) + 1,
                  std::floor((heading_max_ - heading_min_) / heading_resolution_) + 1,
                  v_norm_sample_num);
    equal_ptr = std::make_shared<NodeEqual>();
    state_set_ptr =
        std::make_shared<std::unordered_set<Node, NodeHash, NodeEqual>>(10, *hash_ptr, *equal_ptr);
    black_list =
        std::make_shared<std::unordered_set<Node, NodeHash, NodeEqual>>(10, *hash_ptr, *equal_ptr);

    // std::unordered_set<Point, PointHash, PointEqual> points(10, hashFunction, equalFunction);
}

void HybridAStarSLTPlanner::constructHash(long long x_range_in, long long y_range_in,
                                          long long heading_range_in, long long vx_range_in) {
    hash_ptr = std::make_shared<NodeHash>(x_range_in, y_range_in, heading_range_in, vx_range_in);
}

void HybridAStarSLTPlanner::calculateHMap() {
    heu_map_.resize(std::floor((heading_max_ - heading_min_) / heading_resolution_) + 1);
    for (int i = 0; i < heu_map_.size(); ++i) {
        heu_map_.at(i).resize(std::floor((x_max_ - x_min_) / x_resolution_) + 1,
                              std::floor((y_max_ - y_min_) / y_resolution_) + 1);
        // NOTE -(lxl) accept heu_map ignoring heading.
        for (size_t j = 0; j < heu_map_.at(i).rows(); ++j)
            for (size_t k = 0; k < heu_map_.at(i).cols(); ++k)
                heu_map_.at(i)(j, k) =
                    std::sqrt((j - target_node_.pos()->x()) * (j - target_node_.pos()->x()) +
                              (k - target_node_.pos()->y()) * (k - target_node_.pos()->y()));
    }
}

bool HybridAStarSLTPlanner::syspendCondition(const Node& cur_node, const Node& tgt_node) const {
    return ((cur_node.pos()->x() - tgt_node.pos()->x()) *
                (cur_node.pos()->x() - tgt_node.pos()->x()) * x_resolution_ * x_resolution_ +
            (cur_node.pos()->y() - tgt_node.pos()->y()) *
                (cur_node.pos()->y() - tgt_node.pos()->y()) * y_resolution_ * y_resolution_) <
           (2 * 2);
    // return  cur_node.pos()->x() == tgt_node.pos()->x() &&
    // cur_node.pos()->y() == tgt_node.pos()->y();
}

void HybridAStarSLTPlanner::planLoop() {
    PoseTraj plan_traj_plan;
    // TODO - (lxl) add slt plan algorithm here !
    // NOTE - (lxl) first of all, single hybrid a*

    searchLoop();
    AWARN << "backtrace start !!!";
    auto traj_ptr = target_node_.parrent_ptr();
    if (traj_ptr == nullptr) AFATAL << "Fail to plan !";
    // int accumulate_num = 1;
    plan_traj_plan.push_back(Node2Pose(target_node_));
    while (traj_ptr != nullptr) {
        plan_traj_plan.push_back(Node2Pose(*traj_ptr));
        traj_ptr = traj_ptr->parrent_ptr();
        // ++accumulate_num;
    }
    ADEBUG << "Found path size is : " << plan_traj_plan.size();
    AWARN << "backtrace end !!!";
    Scenario::Instance()->MutableEgoVeh().MutablePlanTraj() = plan_traj_plan;

    // ANCHOR - debug:
    for (int i = 0; i < Scenario::Instance()->EgoVeh().PlanTraj().size(); ++i) {
        ADEBUG << "backtrace pt: ";
        ADEBUG
            << "x: "
            << std::get<0>(Scenario::Instance()->EgoVeh().PlanTraj().at(i)) * x_resolution_ + x_min_
            << "y: "
            << std::get<1>(Scenario::Instance()->EgoVeh().PlanTraj().at(i)) * y_resolution_ + y_min_
            << "heading: "
            << std::get<2>(Scenario::Instance()->EgoVeh().PlanTraj().at(i)) * heading_resolution_ +
                   heading_min_;
    }
}

bool HybridAStarSLTPlanner::checkNodeCollision(Node test_node) {
    // travel veh in cur_t, check box geometry collision.

    auto node_x = test_node.pos()->x() * x_resolution_;
    auto node_y = test_node.pos()->y() * y_resolution_;
    int time_index = test_node.pos()->t() * t_resolution;

    auto ele_pos = Scenario::Instance()->Veh1().PredTraj();
    // ADEBUG<<"ele_pos.size(): "<<ele_pos.size();
    // ADEBUG<<"time_index: "<<time_index;
    auto obs_x = ele_pos.at(time_index).at(0);
    auto obs_y = ele_pos.at(time_index).at(1);
    // ADEBUG<<"node_x: "<<node_x<<"node_y: "<<node_y;
    // ADEBUG<<"obs_1x is: "<<obs_x<<"obs_y: "<<obs_y;
    if ((node_x - obs_x) * (node_x - obs_x) + (node_y - obs_y) * (node_y - obs_y) <
        collision_radius * collision_radius) {
        ++collision_debug_failure_;
        return true;
    }

    ele_pos = Scenario::Instance()->Veh2().PredTraj();
    obs_x = ele_pos.at(time_index).at(0);
    obs_y = ele_pos.at(time_index).at(1);
    // ADEBUG<<"obs2x is : "<<obs_x<< "obs2_y is : "<<obs_y;

    if ((node_x - obs_x) * (node_x - obs_x) + (node_y - obs_y) * (node_y - obs_y) <
        collision_radius * collision_radius) {
        ++collision_debug_failure_;
        return true;
    }
    ++collision_debug_success_;
    return false;
}

vector<Node> HybridAStarSLTPlanner::getNearestNode(Node& cur_node, vector<double>& ds) {
    vector<Node> ret;

    // double v_norm = sqrt(cur_node.pos()->vx() * cur_node.pos()->vx() + cur_node.pos()->vy() *
    // cur_node.pos()->vy()); double v_norm = cur_node.pos()->vnorm()* v_norm_resolution_;

    for (int i = 0; i < kappa_sample_num; ++i) {
        // double dt = i * t_resolution;
        // TODO - (lxl) travel kappa.
        double kappa_sample =
            ::rina::common::math::lerp(kappa_min, 0, kappa_max, kappa_sample_num, i);
        for (int j = 0; j < a_heading_sample_num; ++j) {
            double a_sample = ::rina::common::math::lerp(a_heading_min, 0, a_heading_max,
                                                         a_heading_sample_num, j);

            double nei_heading = ::rina::common::math::Clamp(
                (cur_node.pos()->heading() * heading_resolution_ + heading_min_) +
                    kappa_sample * cur_node.pos()->vnorm() * v_norm_resolution_ * t_resolution,
                heading_min_, heading_max_);
            double nei_vnorm = ::rina::common::math::Clamp(
                cur_node.pos()->vnorm() * v_norm_resolution_ + v_norm_min + a_sample * t_resolution,
                v_norm_min, v_norm_max);
            // double nei_vx = ::rina::common::math::Clamp(cur_node.pos()->vx() * v_norm_resolution_
            // + a_sample * std::cos(cur_node.pos()->heading()*heading_resolution_) * t_resolution,
            // v_norm_min, v_norm_max);
            // //NOTE - (lxl) ay is v^2 * kappa // v_norm * v_norm * kappa_sample;
            // double nei_vy =  ::rina::common::math::Clamp(cur_node.pos()->vy() *
            // v_norm_resolution_ + a_sample *
            // std::sin(cur_node.pos()->heading()*heading_resolution_) * t_resolution, v_norm_min,
            // v_norm_max);
            double nei_x = ::rina::common::math::Clamp(
                cur_node.pos()->x() * x_resolution_ + x_min_ +
                    nei_vnorm *
                        std::cos((cur_node.pos()->heading() * heading_resolution_ + heading_min_)) *
                        t_resolution,
                x_min_, x_max_);
            double nei_y = ::rina::common::math::Clamp(
                cur_node.pos()->y() * y_resolution_ + y_min_ +
                    nei_vnorm *
                        std::sin((cur_node.pos()->heading() * heading_resolution_ + heading_min_)) *
                        t_resolution,
                y_min_, y_max_);
            // ADEBUG<<"heading is "<<cur_node.pos()->heading() * heading_resolution_<<" dx is : "<<
            // nei_vnorm *std::cos(cur_node.pos()->heading() * heading_resolution_) *
            // t_resolution<<" dy is : "<<nei_vnorm *std::sin(cur_node.pos()->heading() *
            // heading_resolution_) * t_resolution;

            // auto c2d=[](double x_c, double y_c, double heading_c, double vx_c, double vy_c,
            // double t_c)->DiscreteState{
            //     return DiscreteState(std::round((x_c - x_min_)/x_resolution_), std::round((y_c -
            //     y_min_)/y_resolution_), 0, std::round((heading_c -
            //     heading_min_)/heading_resolution_), \
            //      std::round((vx_c - v_norm_min)/v_norm_resolution_), std::round((vy_c -
            //      v_norm_min)/v_norm_resolution_), std::round(t_c/t_resolution));
            // };
            auto pos_ptr = std::make_shared<DiscreteState>(
                c2d(nei_x, nei_y, nei_heading, nei_vnorm,
                    cur_node.pos()->t() * t_resolution + t_resolution));
            auto nei_node = Node(pos_ptr);
            // ADEBUG<<"t is : "<<pos_ptr->t();
            nei_node.setParrentPtr(&cur_node);
            // ADEBUG<<"kappa_sample : "<<kappa_sample<<" a_sample: "<<a_sample<<"nei_vx:
            // "<<nei_vx<<"nei_vy: "<<nei_vy<<"nei_x: "<<nei_x<<"nei_y: "<<nei_y;
            if (!checkNodeCollision(nei_node)) {
                // ADEBUG<<"aviable node";
                ret.push_back(nei_node);
                // cal arc length.
                ds.push_back((nei_heading - cur_node.pos()->heading() * heading_resolution_) /
                             kappa_sample);
            }
        }
    }
    return ret;
}

void HybridAStarSLTPlanner::searchLoop() {
    // ADEBUG<<"WTF:"<<scenario_->ego_veh.plan_traj_.at(0).at(0);
    auto x_ori = Scenario::Instance()->EgoVeh().VehState().x();
    auto y_ori = Scenario::Instance()->EgoVeh().VehState().y();
    auto heading_ori = Scenario::Instance()->EgoVeh().VehState().heading();
    auto vnorm_ori = Scenario::Instance()->EgoVeh().VehState().vnorm();
    int t_init = 0;
    auto w = std::make_shared<DiscreteState>(c2d(x_ori, y_ori, heading_ori, vnorm_ori, t_init));
    Node first_node(w);
    pri_que_.push(std::make_shared<Node>(first_node));
    // printf("xrange: %lld", black_list->hash_function().x_range);
    // printf("xrange: %lld", black_list->hash_function().y_range);
    // printf("xrange: %lld", black_list->hash_function().heading_range);
    long long debug_loop_tick = 0;
    for (; !pri_que_.empty();) {
        auto cur_node = pri_que_.top();
        pri_que_.pop();
        if (syspendCondition(*cur_node, target_node_)) {
            target_node_.setParrentPtr(cur_node->parrent_ptr());
            AERROR << "Found a feasible path !!!";
            return;
        }
        if (black_list->count(*cur_node)) continue;
        black_list->insert(*cur_node);
        // NOTE - plan only in 10s.
        if (cur_node->pos()->t() == 100) continue;
        AWARN << "loop " << debug_loop_tick << " starts, que_size is " << pri_que_.size()
              << " black list size is: " << black_list->size();
        AWARN << "Tick Node (x:" << pri_que_.top()->pos()->x()
              << ",y:" << pri_que_.top()->pos()->y()
              << ",heading:" << pri_que_.top()->pos()->heading()
              << ",vx:" << pri_que_.top()->pos()->vnorm() << ")";
        AWARN << "Tick Node (t:" << pri_que_.top()->pos()->t() << ")";
        vector<double> ds;
        // ADEBUG<<"find neighbor start";
        vector<Node> neighbors = getNearestNode(*cur_node, ds);
        AWARN << "loop " << debug_loop_tick << ": neightbor size is" << neighbors.size();
        ++debug_loop_tick;
        // if(debug_loop_tick ==10)
        //     assert(1==2);
        for (size_t i = 0; i < neighbors.size(); ++i) {
            auto& ele = neighbors.at(i);

            // if find a feasible not best trajectory
            // ADEBUG<<"syspend condition start";
            if (syspendCondition(ele, target_node_)) {
                target_node_.setParrentPtr(ele.parrent_ptr());
                AERROR << "Found a feasible path !!!";
                return;
            }
            if (black_list->count(ele)) continue;
            ele.setG(ele.parrent_ptr()->g() + t_cost_weight * t_resolution +
                     s_cost_weight * ds.at(i));
            ele.setH(heu_map_.at(ele.pos()->heading())(ele.pos()->x(), ele.pos()->y()) * 10000);

            auto iter = state_set_ptr->find(ele);
            if (iter == state_set_ptr->end()) {
                state_set_ptr->insert(ele);
                pri_que_.push(std::make_shared<Node>(ele));
            } else if (ele.f() < iter->f()) {
                // copy
                //  auto cp = *iter;
                //  Node cp;
                state_set_ptr->erase(iter);
                // cp.setG(ele.g());
                // cp.setH(ele.h());
                // cp.setParrentPtr(ele.parrent_ptr());
                state_set_ptr->insert(ele);
                // NOTE - (lxl)should replace the old node with the new one in pri_que,but it's hard
                // to delete.
                pri_que_.push(std::make_shared<Node>(ele));
            }
        }
    }
}

/*
cilqr solver

*/

CIlqrSLTPlanner::CIlqrSLTPlanner(const GlobalConfig* const config) : is_first_solve(true) {
    dt = config->get_config<double>("delta_t");
    N = config->get_config<int>("lqr/N");
    nx = config->get_config<int>("lqr/nx");
    nu = config->get_config<int>("lqr/nu");

    state_weight = Eigen::Matrix4d::Zero();
    state_weight(0, 0) = config->get_config<double>("lqr/w_pos");
    state_weight(1, 1) = config->get_config<double>("lqr/w_pos");
    state_weight(2, 2) = config->get_config<double>("lqr/w_vel");
    state_weight(3, 3) = config->get_config<double>("lqr/w_yaw");
    ctrl_weight = Eigen::Matrix2d::Zero();
    ctrl_weight(0, 0) = config->get_config<double>("lqr/w_acc");
    ctrl_weight(1, 1) = config->get_config<double>("lqr/w_stl");

    use_last_solution = config->get_config<bool>("lqr/use_last_solution");
    std::string solve_type_str = config->get_config<std::string>("lqr/slove_type");
    // if (solve_type_str == "alm") {
    //     solve_type = SolveType::ALM;
    // } else
    if (solve_type_str == "barrier") {
        solve_type = SolveType::BARRIER;
    } else {
        AERROR << "The slove_type can only be barrier or alm, default set to barrier!";
        solve_type = SolveType::BARRIER;
    }
    if (solve_type == SolveType::BARRIER) {
        obstacle_exp_q1 = config->get_config<double>("lqr/obstacle_exp_q1");
        obstacle_exp_q2 = config->get_config<double>("lqr/obstacle_exp_q2");
        state_exp_q1 = config->get_config<double>("lqr/state_exp_q1");
        state_exp_q2 = config->get_config<double>("lqr/state_exp_q2");
    }
    //  else if (solve_type == SolveType::ALM) {
    //     alm_rho_init = config->get_config<double>("lqr/alm_rho_init");
    //     alm_gamma = config->get_config<double>("lqr/alm_gamma");
    //     max_rho = config->get_config<double>("lqr/max_rho");
    //     max_mu = config->get_config<double>("lqr/max_mu");
    // }

    max_iter = config->get_config<int>("iteration/max_iter");
    init_lamb = config->get_config<double>("iteration/init_lamb");
    lamb_decay = config->get_config<double>("iteration/lamb_decay");
    lamb_amplify = config->get_config<double>("iteration/lamb_amplify");
    max_lamb = config->get_config<double>("iteration/max_lamb");
    convergence_threshold = config->get_config<double>("iteration/convergence_threshold");
    accept_step_threshold = config->get_config<double>("iteration/accept_step_threshold");
    alpha_decay = config->get_config<double>("iteration/alpha_decay");

    wheelbase = config->get_config<double>("vehicle/wheelbase");
    width = config->get_config<double>("vehicle/width");
    length = config->get_config<double>("vehicle/length");
    velo_max = config->get_config<double>("vehicle/velo_max");
    velo_min = config->get_config<double>("vehicle/velo_min");
    yaw_lim = config->get_config<double>("vehicle/yaw_lim");
    acc_max = config->get_config<double>("vehicle/acc_max");
    acc_min = config->get_config<double>("vehicle/acc_min");
    stl_lim = config->get_config<double>("vehicle/stl_lim");
    double d_safe = config->get_config<double>("vehicle/d_safe");
    std::string reference_point_string = config->get_config<std::string>("vehicle/reference_point");
    reference_point = ReferencePoint::GravityCenter;
    if (reference_point_string == "rear_center") {
        reference_point = ReferencePoint::RearCenter;
    }

    obs_attr = {width, length, d_safe};
    l_xu.setZero(N * nx, nu);
    l_ux.setZero(N * nu, nx);
    l_u_barrier.setZero(N, nu);
    l_x_barrier.setZero(N + 1, nx);
    l_uu_barrier.setZero(N * nu, nu);
    l_xx_barrier.setZero((N + 1) * nx, nx);
    l_u_prime.setZero(N, nu);
    l_x_prime.setZero(N + 1, nx);

    last_solve_J = std::numeric_limits<double>::max();
}

Eigen::Vector4d CIlqrSLTPlanner::kinematic_propagate(
    const Eigen::Vector4d& cur_x, const Eigen::Vector2d& cur_u, double dt, double wheelbase,
    ReferencePoint ref_point /* = ReferencePoint::GravityCenter */) {
    double beta = atan(tan(cur_u[1] / 2));
    Eigen::Vector4d next_x;
    // AWARN << "kinematic propagate!";
    // ADEBUG << "cur_x: " << cur_x;
    // ADEBUG << "cur_u: " << cur_u;
    // clang-format off
    if (ref_point == ReferencePoint::RearCenter) {
        next_x << cur_x[0] + cur_x[2] * cos(cur_x[3]) * dt,
                  cur_x[1] + cur_x[2] * sin(cur_x[3]) * dt,
                  cur_x[2] + cur_u[0] * dt,
                  cur_x[3] + cur_x[2] * tan(cur_u[1]) * dt / wheelbase;
    } else {
        next_x << cur_x[0] + cur_x[2] * cos(beta + cur_x[3]) * dt,
                  cur_x[1] + cur_x[2] * sin(beta + cur_x[3]) * dt,
                  cur_x[2] + cur_u[0] * dt,
                  cur_x[3] + 2 * cur_x[2] * sin(beta) * dt / wheelbase;
    }
    // clang-format on
    // ADEBUG << "next_x: " << next_x;
    return next_x;
}

Eigen::MatrixX4d CIlqrSLTPlanner::const_velo_prediction(const Eigen::Vector4d& x0, size_t steps,
                                                        double dt, double wheelbase) {
    Eigen::Vector2d cur_u = Eigen::Vector2d::Zero();
    Eigen::MatrixX4d predicted_states = Eigen::MatrixX4d::Zero(steps + 1, 4);

    predicted_states.row(0) = x0;
    Eigen::Vector4d cur_x = x0;
    for (size_t i = 0; i < steps; ++i) {
        Eigen::Vector4d next_x = kinematic_propagate(cur_x, cur_u, dt, wheelbase, reference_point);
        cur_x = next_x;
        predicted_states.row(i + 1) = next_x;
    }

    return predicted_states;
}

std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> CIlqrSLTPlanner::get_init_traj(
    const Eigen::Vector4d x0) {
    Eigen::MatrixX2d init_u = Eigen::MatrixX2d::Zero(N, 2);
    // asuming u is zero,only propagate from init state msg.
    Eigen::MatrixX4d init_x = const_velo_prediction(x0, N, dt, wheelbase);
    return std::make_tuple(init_u, init_x);
}

std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> CIlqrSLTPlanner::get_init_traj_increment(
    const Eigen::Vector4d& x0) {
    // TODO - if last_solve_u is empty, use get_init_traj instead.
    Eigen::MatrixX2d init_u = Eigen::MatrixX2d::Zero(N, 2);
    init_u.block(0, 0, N - 1, 2) = last_solve_u.block(
        1, 0, N - 1, 2);  // using last_frame deferring one step output as init u.
    init_u.block(N - 1, 0, 1, 2) =
        last_solve_u.block(N - 1, 0, 1, 2);  // last step is using last frame last step output.

    Eigen::MatrixX4d init_x = Eigen::MatrixX4d::Zero(N + 1, 4);
    init_x.row(0) = x0;
    Eigen::Vector4d cur_x = x0;
    for (size_t i = 0; i < N; ++i) {
        // propagate to states using setted init u.
        Eigen::Vector4d next_x =
            kinematic_propagate(cur_x, init_u.row(i).transpose(), dt, wheelbase, reference_point);
        cur_x = next_x;
        init_x.row(i + 1) = next_x;
    }

    return std::make_tuple(init_u, init_x);
}

// travel ref_line to find match pt.
Eigen::MatrixX3d CIlqrSLTPlanner::get_ref_exact_points(const Eigen::MatrixX4d& x,
                                                       const ReferenceLine& ref_waypoints) {
    uint16_t x_shape = x.rows();
    uint16_t start_index = 0;
    Eigen::MatrixX3d ref_exact_points = Eigen::MatrixX3d::Zero(x_shape, 3);

    for (uint16_t i = 0; i < x_shape; ++i) {
        int32_t min_idx = -1;
        double min_distance = std::numeric_limits<double>::max();
        for (size_t j = start_index; j < ref_waypoints.size(); ++j) {
            double cur_distance =
                hypot(x(i, 0) - ref_waypoints.x().at(j), x(i, 1) - ref_waypoints.y().at(j));
            if (min_idx < 0 || cur_distance < min_distance) {
                min_idx = j;
                min_distance = cur_distance;
            } else {
                break;
            }
        }
        ref_exact_points(i, 0) = ref_waypoints.x().at(min_idx);
        ref_exact_points(i, 1) = ref_waypoints.y().at(min_idx);
        ref_exact_points(i, 2) = ref_waypoints.yaw().at(min_idx);
        // NOTE - comment means taking env veh in other direction into consideration
        //  start_index = min_idx;
    }

    return ref_exact_points;
}

Eigen::Vector2d CIlqrSLTPlanner::get_obstacle_avoidance_constr(const Eigen::Vector4d& ego_state,
                                                               const Eigen::Vector3d& obs_state) {
    auto [ego_front, ego_rear] = utils::get_vehicle_front_and_rear_centers(
        ego_state, wheelbase,
        reference_point);  // use wheelbase and yawangle to get front and rear pts.

    Eigen::Vector2d ellipse_ab = utils::get_ellipsoid_obstacle_scales(
        obs_attr, 0.5 * width);  // use half width to get ellipsoid ab, adding safety_buffer
    // ADEBUG << "ellipse_ab: " << ellipse_ab;
    // determine whether front&raer pts is inside ellipse,using ellipse equation minus margin.
    double front_safety_margin = utils::ellipsoid_safety_margin(ego_front, obs_state, ellipse_ab);
    double rear_safety_margin = utils::ellipsoid_safety_margin(ego_rear, obs_state, ellipse_ab);
    // ADEBUG << "ego_front: " << ego_front;
    // ADEBUG << "ego_rear: " << ego_rear;
    // ADEBUG << "ellipse_ab: " << ellipse_ab;
    // ADEBUG << "obs_state: " << obs_state;
    // ADEBUG << "front_safety_margin: " << front_safety_margin;
    // ADEBUG << "rear_safety_margin: " << rear_safety_margin;
    return Eigen::Vector2d{front_safety_margin, rear_safety_margin};
}
Eigen::MatrixX4d CIlqrSLTPlanner::dr_position_by_input(const Eigen::Vector4d& ego_state,
                                                       const Eigen::Vector2d pred_u,
                                                       double wheelbase, double t_resolution,
                                                       size_t n_steps,
                                                       const double pred_heading_min,
                                                       const double pred_heading_max) {
    Eigen::MatrixX4d dr_traj = Eigen::MatrixX4d::Zero(n_steps, 4);
    Eigen::Vector4d cur_x = ego_state;
    dr_traj.row(0) = cur_x;
    const double pred_a = pred_u[0];
    const double pred_stl = pred_u[1];
    for (size_t i = 1; i < n_steps; ++i) {
        dr_traj.row(i) = Eigen::Vector4d(
            dr_traj.row(i - 1)[0] +
                dr_traj.row(i - 1)[3] * t_resolution * std::cos(dr_traj.row(i - 1)[2]) +
                0.5 * pred_a * t_resolution * t_resolution * std::cos(dr_traj.row(i - 1)[2]),
            dr_traj.row(i - 1)[1] +
                dr_traj.row(i - 1)[3] * t_resolution * std::sin(dr_traj.row(i - 1)[2]) +
                0.5 * pred_a * t_resolution * t_resolution * std::sin(dr_traj.row(i - 1)[2]),
            ::rina::common::math::Clamp(
                dr_traj.row(i - 1)[2] +
                    (dr_traj.row(i - 1)[3] / wheelbase) * std::tan(pred_stl) * t_resolution,
                pred_heading_min, pred_heading_max),
            std::fmax(dr_traj.row(i - 1)[3] + pred_a * t_resolution, 0.0));
    }
    return dr_traj;
}
Eigen::MatrixX2d CIlqrSLTPlanner::get_variance(double pred_min_dec, double pred_max_acc,
                                               double pred_max_stl, double pred_min_stl,
                                               double pred_acc, double pred_stl,
                                               const Eigen::Vector4d& ego_state, double wheelbase,
                                               double t_resolution, Eigen::MatrixX4d& pred_traj) {
    constexpr size_t dr_size = 4;
    constexpr double pred_heading_min = -M_PI / 3.0, pred_heading_max = M_PI / 3.0;
    constexpr size_t n_steps = 80;

    std::vector<Eigen::MatrixX4d> dr_outputs;
    dr_outputs.resize(dr_size);

    dr_outputs.at(0) =
        dr_position_by_input(ego_state, Eigen::Vector2d{pred_min_dec, pred_stl}, wheelbase,
                             t_resolution, n_steps, pred_heading_min, pred_heading_max);
    dr_outputs.at(1) =
        dr_position_by_input(ego_state, Eigen::Vector2d{pred_max_acc, pred_stl}, wheelbase,
                             t_resolution, n_steps, pred_heading_min, pred_heading_max);
    dr_outputs.at(2) =
        dr_position_by_input(ego_state, Eigen::Vector2d{pred_acc, pred_min_stl}, wheelbase,
                             t_resolution, n_steps, pred_heading_min, pred_heading_max);
    dr_outputs.at(3) =
        dr_position_by_input(ego_state, Eigen::Vector2d{pred_acc, pred_max_stl}, wheelbase,
                             t_resolution, n_steps, pred_heading_min, pred_heading_max);
    Eigen::MatrixX2d variance_lon_lat = Eigen::MatrixX2d::Zero(n_steps, 2);
    assert(dr_outputs[0].rows() == dr_outputs[1].rows());
    assert(dr_outputs[1].rows() == dr_outputs[2].rows());
    assert(dr_outputs[2].rows() == dr_outputs[3].rows());
    size_t n_rows = dr_outputs[0].rows();
    for (size_t index = 0; index < n_rows; ++index) {
        double lon_dev1, lon_dev2;
        lon_dev1 =
            ::rina::common::math::Clamp(pred_traj.row(index)[0] - dr_outputs.at(0).row(index)[0],
                                        1e-6, std::numeric_limits<double>::max());
        lon_dev2 =
            ::rina::common::math::Clamp(dr_outputs.at(1).row(index)[0] - pred_traj.row(index)[0],
                                        1e-6, std::numeric_limits<double>::max());
        variance_lon_lat.row(index)[0] =
            min(lon_dev1, lon_dev2) > 1e-6 ? std::min(lon_dev1, lon_dev2) / 3.0 : 0.1;

        double lon_dev3, lon_dev4;
        lon_dev3 =
            ::rina::common::math::Clamp(pred_traj.row(index)[0] - dr_outputs.at(2).row(index)[0],
                                        1e-6, std::numeric_limits<double>::max());
        lon_dev4 =
            ::rina::common::math::Clamp(dr_outputs.at(3).row(index)[0] - pred_traj.row(index)[0],
                                        1e-6, std::numeric_limits<double>::max());
        variance_lon_lat.row(index)[1] =
            min(lon_dev3, lon_dev4) > 1e-6 ? std::min(lon_dev3, lon_dev4) / 3.0 : 0.1;
    }
    return variance_lon_lat;
}
Eigen::Vector2d CIlqrSLTPlanner::get_contingency_avoidance_constr(const Eigen::Vector4d& ego_state,
                                                                  const Eigen::Vector3d& obs_state,
                                                                  Eigen::Vector2d obj_variance) {
    // 1.0/sqrt(2*M_PI)*obj_variances[0](
    auto [ego_front, ego_rear] = utils::get_vehicle_front_and_rear_centers(
        ego_state, wheelbase,
        reference_point);  // use wheelbase and yawangle to get front and rear pts.

    // Eigen::Vector2d ellipse_ab = utils::get_ellipsoid_obstacle_scales(
    //     obs_attr, 0.5 * width);  // use half width to get ellipsoid ab, adding safety_buffer
    // // ADEBUG << "ellipse_ab: " << ellipse_ab;
    // // determine whether front&raer pts is inside ellipse,using ellipse equation minus margin.
    double front_safety_margin =
        utils::get_contingency_avoidance_margin(ego_front, obs_state, obj_variance);
    double rear_safety_margin =
        utils::get_contingency_avoidance_margin(ego_rear, obs_state, obj_variance);
    return Eigen::Vector2d{front_safety_margin, rear_safety_margin};
}

double CIlqrSLTPlanner::get_bound_constr(double variable, double bound, BoundType bound_type) {
    if (bound_type == BoundType::UPPER) {
        return variable - bound;
    } else {
        return bound - variable;
    }
}

// std::tuple<Eigen::MatrixX4d, Eigen::Vector4d> CIlqrSLTPlanner::ParseObjInformation(
//     const std::vector<Pose>& obs_preds) const {
//     Eigen::MatrixX4d a = Eigen::MatrixX4d::Zero(obs_preds.size(), 4);
//     for (size_t i = 0; i < obs_preds.size(); ++i) {
//         a.row(i) << obs_preds[i][0], obs_preds[i][1], obs_preds[i][2], obs_preds[i][3];
//     }
//     Eigen::Vector4d b;
//     b << obs_preds[0][0], obs_preds[0][1], obs_preds[0][2], obs_preds[0][3];
//     return std::make_tuple(a, b);
// }

double CIlqrSLTPlanner::get_total_cost(const Eigen::MatrixX2d& u, const Eigen::MatrixX4d& x,
                                       const ReferenceLine ref_waypoints, double ref_velo,
                                       const std::vector<std::vector<Pose>>& obs_preds,
                                       const Eigen::Vector2d& road_borders) {
    size_t num_obstacles = obs_preds.size();

    // NOTE - get ref_x from input
    Eigen::MatrixX3d ref_exact_points = get_ref_exact_points(x, ref_waypoints);
    Eigen::VectorXd ref_velocity = Eigen::VectorXd(N + 1);
    ref_velocity.setConstant(ref_velo);
    Eigen::MatrixX4d ref_states(N + 1, 4);
    ref_states << ref_exact_points.block(0, 0, N + 1, 2), ref_velocity,
        ref_exact_points.col(2);  // x,y,v_ref,heading
    // state_weight is diagonal matrix, [kx, ky, kv, kheading]
    double state_cost = ((x - ref_states) * state_weight * (x - ref_states).transpose()).trace();
    double ctrl_energy = (u * ctrl_weight * u.transpose()).trace();
    double J_prime = state_cost + ctrl_energy;
    double J_barrier = 0.;
    constexpr double pred_min_dec = -2.0, pred_max_acc = 2.0, pred_max_stl = M_PI / 6.0,
                     pred_min_stl = -M_PI / 6.0;
    constexpr double pred_acc = 1.0, pred_stl = 0.0;

    const size_t obj_num = obs_preds.size();

    // obj_variances.resize(obj_num);

    // for (size_t obj_index = 0; obj_index < obj_num; ++obj_index) {
    //     Eigen::MatrixX4d pred_traj;
    //     Eigen::Vector4d obj_state;
    //     std::tie(obj_state, pred_traj) = ParseObjInformation(obs_preds[obj_index]);

    //     obj_variances[obj_index] =
    //         get_variance(pred_min_dec, pred_max_acc, pred_max_stl, pred_min_stl, pred_acc,
    //         pred_stl,
    //                      obj_state, wheelbase, t_resolution, pred_traj);
    // }

    for (size_t k = 1; k < N + 1; ++k) {
        Eigen::Vector2d u_k = u.row(k - 1);
        Eigen::Vector4d x_k = x.row(k);
        Eigen::Vector3d ref_x_k = ref_exact_points.row(k);
        // constrian of a
        double acc_up_constr = get_bound_constr(u_k[0], acc_max, BoundType::UPPER);
        double acc_lo_constr = get_bound_constr(u_k[0], acc_min, BoundType::LOWER);
        // constrain of stl
        double stl_up_constr = get_bound_constr(u_k[1], stl_lim, BoundType::UPPER);
        double stl_lo_constr = get_bound_constr(u_k[1], -stl_lim, BoundType::LOWER);
        // constrin of v
        double v_up_constr = get_bound_constr(x_k[2], velo_max, BoundType::UPPER);
        double v_lo_constr = get_bound_constr(x_k[2], velo_min, BoundType::LOWER);
        // ADEBUG << "acc_max: " << acc_max << " acc_min: " << acc_min;
        // ADEBUG << "stl_lim: " << stl_lim;
        // ADEBUG << "velo_max: " << velo_max << " velo_min: " << velo_min;
        // constriobs_j_pred_kan of d

        double d_sign =
            (x_k[1] - ref_x_k[1]) * cos(ref_x_k[2]) - (x_k[0] - ref_x_k[0]) * sin(ref_x_k[2]);
        // constrian of l
        // NOTE - cross product to get lateral offset sign

        double cur_d = utils::sign(d_sign) * hypot(x_k[0] - ref_x_k[0], x_k[1] - ref_x_k[1]);
        double pos_up_constr =
            get_bound_constr(cur_d, road_borders[0] - width / 2, BoundType::UPPER);
        double pos_lo_constr =
            get_bound_constr(cur_d, road_borders[1] + width / 2, BoundType::LOWER);

        double J_barrier_k = 0;
        J_barrier_k = exp_barrier(acc_up_constr, state_exp_q1, state_exp_q2) +
                      exp_barrier(acc_lo_constr, state_exp_q1, state_exp_q2) +
                      exp_barrier(stl_up_constr, state_exp_q1, state_exp_q2) +
                      exp_barrier(stl_lo_constr, state_exp_q1, state_exp_q2) +
                      exp_barrier(v_up_constr, state_exp_q1, state_exp_q2) +
                      exp_barrier(v_lo_constr, state_exp_q1, state_exp_q2) +
                      exp_barrier(pos_up_constr, state_exp_q1, state_exp_q2) +
                      exp_barrier(pos_lo_constr, state_exp_q1, state_exp_q2);
        // obs avoidance contraints
        // AWARN << "num_obstacles: " << num_obstacles;

        // generate obstacle prediction position distribution.

        for (size_t j = 0; j < num_obstacles; ++j) {
            Eigen::Vector3d obs_j_pred_k;
            obs_j_pred_k << obs_preds[j][k].at(0), obs_preds[j][k].at(1), obs_preds[j][k].at(3);
            Eigen::Vector2d obs_j_constr = get_obstacle_avoidance_constr(x_k, obs_j_pred_k);
            // AWARN << "obs_j_constr: " << obs_j_constr.transpose();
            J_barrier_k += exp_barrier(obs_j_constr[0], obstacle_exp_q1, obstacle_exp_q2);
            J_barrier_k += exp_barrier(obs_j_constr[1], obstacle_exp_q1, obstacle_exp_q2);
            // NOTE - add prediction pos contingency avoidance constraint
            // Eigen::Vector2d pred_obs_j_constr =
            //     get_contingency_avoidance_constr(x_k, obs_j_pred_k, obj_variances[j].row(k));
            // J_barrier_k += exp_barrier(pred_obs_j_constr[0], obstacle_exp_q1, obstacle_exp_q2);
            // J_barrier_k += exp_barrier(pred_obs_j_constr[1], obstacle_exp_q1, obstacle_exp_q2);
        }
        J_barrier += J_barrier_k;
    }
    double J_total = J_prime + J_barrier;
    return J_total;
}

std::tuple<Eigen::VectorXd, Eigen::MatrixXd> CIlqrSLTPlanner::exp_barrier_derivative_and_Hessian(
    double c, Eigen::VectorXd c_dot, double q1, double q2) {
    double b = q1 * exp(q2 * c);
    Eigen::VectorXd df_du = q2 * b * c_dot;
    Eigen::MatrixXd df_duu = q2 * q2 * b * c_dot * c_dot.transpose();

    return std::make_tuple(df_du, df_duu);
}

std::tuple<Eigen::Vector4d, Eigen::Vector4d>
CIlqrSLTPlanner::get_obstacle_avoidance_constr_derivatives(const Eigen::Vector4d& ego_state,
                                                           const Eigen::Vector3d& obs_state) {
    auto [ego_front, ego_rear] =
        utils::get_vehicle_front_and_rear_centers(ego_state, wheelbase, reference_point);
    Eigen::Vector2d ellipse_ab = utils::get_ellipsoid_obstacle_scales(obs_attr, 0.5 * width);
    // NOTE - constrain front and rear point,and opt variable is rear axies point or geometry
    // center.
    // derivative from f to front/rear point.
    Eigen::Vector2d front_safety_margin_over_ego_front =
        utils::ellipsoid_safety_margin_derivatives(ego_front, obs_state, ellipse_ab);
    Eigen::Vector2d rear_safety_margin_over_ego_rear =
        utils::ellipsoid_safety_margin_derivatives(ego_rear, obs_state, ellipse_ab);
    // derivative from front/rear point to opt variable center point.
    auto [ego_front_over_state, ego_rear_over_state] =
        utils::get_vehicle_front_and_rear_center_derivatives(ego_state[3], wheelbase,
                                                             reference_point);
    // chain together
    Eigen::Vector4d front_safety_margin_over_state =
        ego_front_over_state * front_safety_margin_over_ego_front;
    Eigen::Vector4d rear_safety_margin_over_state =
        ego_rear_over_state * rear_safety_margin_over_ego_rear;
    return std::make_tuple(front_safety_margin_over_state, rear_safety_margin_over_state);
}

// std::tuple<Eigen::Vector4d, Eigen::Vector4d>
// CIlqrSLTPlanner::get_obstacle_contingency_avoidance_constr_derivatives(
//     const Eigen::Vector4d& ego_state, const Eigen::Vector3d& obs_state,
//     Eigen::Vector2d obs_variance, Eigen::Vector2d obs_j_contingency_constr) {
//     auto [ego_front, ego_rear] =
//         utils::get_vehicle_front_and_rear_centers(ego_state, wheelbase, reference_point);
//     // Eigen::Vector2d front_safety_margin_over_ego_front =
//     //     utils::ellipsoid_safety_margin_derivatives(ego_front, obs_state, ellipse_ab);
//     return std::tuple<Eigen::Vector4d, Eigen::Vector4d>();  //-2.0 * (ego_state[0] -
//     obs_state[0]) /
//                                                             //(std::pow(obs_variance[0], 2));
// }

std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d, Eigen::Vector2d> CIlqrSLTPlanner::backward_pass(
    const Eigen::MatrixX2d& u, const Eigen::MatrixX4d& x, double lamb,
    const ReferenceLine& ref_waypoints, double ref_velo,
    const std::vector<std::vector<Pose>>& obs_preds, const Eigen::Vector2d& road_borders) {
    utils::TicToc debug_solve_time;

    ADEBUG << "obs_preds.size(): " << obs_preds.size();
    using namespace std;
    // update solve_type
    // if (solve_type == SolveType::BARRIER && current_solve_status != LQRSolveStatus::RUNNING
    // &&
    //     current_solve_status != LQRSolveStatus::FORWARD_PASS_SMALL_STEP) {
    //     current_solve_status = LQRSolveStatus::RUNNING;
    //     return;
    // }
    // current_solve_status = LQRSolveStatus::RUNNING;
    // ANCHOR - f derivates

    Eigen::MatrixX4d df_dx = Eigen::MatrixX4d::Zero(N * 4, 4);
    Eigen::MatrixX2d df_du = Eigen::MatrixX2d::Zero(N * 4, 2);
    for (int i = N - 1; i >= 0; --i) {
        // NOTE - linear at working point
        df_dx.block<4, 4>(i * 4, 0).setIdentity();
        df_du.block<4, 2>(i * 4, 0).setZero();
        // clang-format off
        // df_dx << 1, 0,             cos(x(i, 3)) * dt,  -sin(x(i, 3)) * x(i, 2) * dt,
        //          0, 1,             sin(x(i, 3)) * dt,   x(i, 2) * cos(x(i, 3)) * dt,
        //          0, 0,                             1,                             0,
        //          0, 0, tan(x(i, 3)) * dt / wheelbase,                             1;
        // df_du <<  0 ,                                   0,
        //           0 ,                                   0,
        //           dt,                                   0,
        //           0 , x(i,2)/L/cos(x(i,3))/cos(x(i,3))*dt;
        // clang-format on
        df_dx(i * 4, 2) = cos(x(i, 3)) * dt;
        df_dx(i * 4, 3) = -sin(x(i, 3)) * x(i, 2) * dt;
        df_dx(i * 4 + 1, 2) = sin(x(i, 3)) * dt;
        df_dx(i * 4 + 1, 3) = x(i, 2) * cos(x(i, 3)) * dt;
        // FIXME - why this origin term multiple 2
        df_dx(i * 4 + 3, 2) = tan(x(i, 3)) * dt / wheelbase;

        df_du(i * 4 + 2, 0) = dt;
        df_du(i * 4 + 3, 1) = x(i, 2) / wheelbase / cos(x(i, 3)) / cos(x(i, 3)) * dt;
        // df_dx(i*4+3,3) = x(i, 2) * cos(x(i, 3)) * dt;
    }
    // double debug_cost_time1 = debug_solve_time.toc() * 1000;
    // ADEBUG << "debug_cost_time1: " << debug_cost_time1 << " ms";
    ADEBUG << "solve_type: " << static_cast<int>(solve_type)
           << " current_solve_status: " << static_cast<int>(current_solve_status);
    if (solve_type == SolveType::BARRIER && current_solve_status != LQRSolveStatus::RUNNING &&
        current_solve_status != LQRSolveStatus::FORWARD_PASS_SMALL_STEP) {
        current_solve_status = LQRSolveStatus::RUNNING;
        ADEBUG << "debug_cost_time2 passed";
    } else {
        current_solve_status = LQRSolveStatus::RUNNING;
        // ANCHOR - l derivates
        dl_dx.setZero(N, 4);
        dl_du.setZero(N, 2);
        dl_dxx.setZero(N, 4);
        dl_duu.setZero(N, 2);

        size_t num_obstacles = obs_preds.size();
        Eigen::MatrixX3d ref_exact_points = get_ref_exact_points(x, ref_waypoints);
        Eigen::VectorXd ref_velocitys = Eigen::VectorXd::Constant(N + 1, ref_velo);
        Eigen::MatrixX4d ref_states(N + 1, 4);
        ref_states << ref_exact_points.block(0, 0, ref_exact_points.rows(), 2), ref_velocitys,
            ref_exact_points.col(2);
        // double debug_cost_time2 = debug_solve_time.toc() * 1000;
        // ADEBUG << "debug_cost_time2: " << debug_cost_time1 << " ms";
        // part 1: cost derivatives due to the prime objective
        // ADEBUG << u.rows() << " " << u.cols();
        // ADEBUG << ctrl_weight.rows() << " " << ctrl_weight.cols();
        l_u_prime = 2 * (u * ctrl_weight);  // Eigen::MatrixX2d
        // double debug_cost_time2_1 = debug_solve_time.toc() * 1000;
        // ADEBUG << "debug_cost_time2_1: " << debug_cost_time2_1 << " ms";
        l_x_prime = 2 * (x - ref_states) * state_weight;  // Eigen::MatrixX4d
        // part 2: cost derivatives due to the barrier terms
        // Eigen::MatrixX2d l_u_barrier = Eigen::MatrixX2d::Zero(N, 2);
        // Eigen::MatrixX4d l_x_barrier = Eigen::MatrixX4d::Zero(N + 1, 4);

        // NOTE - second order terms, demension here is not sequzeed cause of sparse(most of
        // derivatives is zero), e.g. l don't have term a_i*stl_j, also don't have a_i*_a_i+1

        // Eigen::MatrixX2d l_uu_barrier = Eigen::MatrixX2d::Zero(N * 2, 2);
        // Eigen::MatrixX4d l_xx_barrier = Eigen::MatrixX4d::Zero((N + 1) * 4, 4);
        // double debug_cost_time2_2 = debug_solve_time.toc() * 1000;
        // ADEBUG << "debug_cost_time2_2: " << debug_cost_time2_2 << " ms";
        Eigen::MatrixX2d l_uu_prime = (2 * ctrl_weight).replicate(N, 1);
        Eigen::MatrixX4d l_xx_prime = (2 * state_weight).replicate(N + 1, 1);
        // Eigen::Vector2d a = {1, 2};
        // input
        // double debug_cost_time3 = debug_solve_time.toc() * 1000;
        // ADEBUG << "debug_cost_time3: " << debug_cost_time3 << " ms";
        for (size_t k = 1; k < N + 1; ++k) {
            // double debug_cost_time_begin = debug_solve_time.toc() * 1000;
            // ADEBUG << "debug_cost_time iter begin: " << debug_cost_time_begin << " ms";
            double acc_up_bound = u(k - 1, 0) - acc_max;
            double acc_low_bound = acc_min - u(k - 1, 0);
            auto [acc_up_barrier_over_u, acc_up_barrier_over_uu] =
                exp_barrier_derivative_and_Hessian(acc_up_bound, Eigen::Vector2d(1, 0),
                                                   state_exp_q1, state_exp_q2);
            auto [acc_low_barrier_over_u, acc_low_barrier_over_uu] =
                exp_barrier_derivative_and_Hessian(acc_low_bound, Eigen::Vector2d(-1, 0),
                                                   state_exp_q1, state_exp_q2);

            double stl_up_bound = u(k - 1, 1) - stl_lim;
            double stl_low_bound = -stl_lim - u(k - 1, 1);
            auto [stl_up_barrier_over_u, stl_up_barrier_over_uu] =
                exp_barrier_derivative_and_Hessian(stl_up_bound, Eigen::Vector2d(0, 1),
                                                   state_exp_q1, state_exp_q2);
            auto [stl_low_barrier_over_u, stl_low_barrier_over_uu] =
                exp_barrier_derivative_and_Hessian(stl_low_bound, Eigen::Vector2d(0, -1),
                                                   state_exp_q1, state_exp_q2);
            l_u_barrier.row(k - 1) =
                acc_up_barrier_over_u.transpose() + acc_low_barrier_over_u.transpose() +
                stl_up_barrier_over_u.transpose() + stl_low_barrier_over_u.transpose();
            // 4 demision
            l_uu_barrier.block(nu * (k - 1), 0, nu, nu) =
                acc_up_barrier_over_uu + acc_low_barrier_over_uu + stl_up_barrier_over_uu +
                stl_low_barrier_over_uu;

            double vel_up_bound = x(k, 2) - velo_max;
            double vel_low_bound = velo_min - x(k, 2);
            Eigen::Vector4d vel_up_constr_over_x = {0, 0, 1, 0};
            Eigen::Vector4d vel_lo_constr_over_x = -1 * vel_up_constr_over_x;
            auto [vel_up_barrier_over_x, vel_up_barrier_over_xx] =
                exp_barrier_derivative_and_Hessian(vel_up_bound, vel_up_constr_over_x, state_exp_q1,
                                                   state_exp_q2);
            auto [vel_low_barrier_over_x, vel_low_barrier_over_xx] =
                exp_barrier_derivative_and_Hessian(vel_low_bound, vel_lo_constr_over_x,
                                                   state_exp_q1, state_exp_q2);

            Eigen::Vector3d ref_x_k = ref_exact_points.row(k);
            double cur_d =
                (x(k, 1) - ref_x_k[1]) * cos(ref_x_k[2]) - (x(k, 0) - ref_x_k[0]) * sin(ref_x_k[2]);
            double pos_up_constr =
                get_bound_constr(cur_d, road_borders[0] - width / 2, BoundType::UPPER);
            double pos_lo_constr =
                get_bound_constr(cur_d, road_borders[1] + width / 2, BoundType::LOWER);
            Eigen::Vector4d pos_up_constr_over_x = {2 * (x(k, 0) - ref_x_k(0)), 0, 0, 0};
            Eigen::Vector4d pos_lo_constr_over_x = -1 * pos_up_constr_over_x;
            // road boarder constraints derivatives and Hessians
            auto [pos_up_barrier_over_x, pos_up_barrier_over_xx] =
                exp_barrier_derivative_and_Hessian(pos_up_constr, pos_up_constr_over_x,
                                                   state_exp_q1, state_exp_q2);
            auto [pos_low_barrier_over_x, pos_low_barrier_over_xx] =
                exp_barrier_derivative_and_Hessian(pos_lo_constr, pos_lo_constr_over_x,
                                                   state_exp_q1, state_exp_q2);

            l_x_barrier.row(k) = vel_up_barrier_over_x + vel_low_barrier_over_x +
                                 pos_up_barrier_over_x + pos_low_barrier_over_x;
            l_xx_barrier.block(4 * k, 0, 4, 4) = vel_up_barrier_over_xx + vel_low_barrier_over_xx +
                                                 pos_up_barrier_over_xx + pos_low_barrier_over_xx;
            // TODO - (lxl) use decisition_delay and predcaution instead of certain cost function.
            // SECTION - calculate sigma array of
            // double debug_cost_time_mid = debug_solve_time.toc() * 1000;
            // ADEBUG << "debug_cost_time_mid: " << debug_cost_time_mid << " ms";
            for (size_t j = 0; j < num_obstacles; ++j) {
                Eigen::Vector3d obs_j_pred_k;
                obs_j_pred_k << obs_preds[j][k].at(0), obs_preds[j][k].at(1), obs_preds[j][k].at(3);
                // ADEBUG << "obs_j_pred_k: " << obs_j_pred_k.transpose();
                Eigen::Vector2d obs_j_constr =
                    get_obstacle_avoidance_constr(x.row(k), obs_j_pred_k);
                auto [obs_j_front_constr_over_x, obs_j_rear_constr_over_x] =
                    get_obstacle_avoidance_constr_derivatives(x.row(k), obs_j_pred_k);
                auto [obs_j_front_barrier_over_x, obs_j_front_barrier_over_xx] =
                    exp_barrier_derivative_and_Hessian(obs_j_constr[0], obs_j_front_constr_over_x,
                                                       obstacle_exp_q1, obstacle_exp_q2);
                auto [obs_j_rear_barrier_over_x, obs_j_rear_barrier_over_xx] =
                    exp_barrier_derivative_and_Hessian(obs_j_constr[1], obs_j_rear_constr_over_x,
                                                       obstacle_exp_q1, obstacle_exp_q2);

                // TODO - add contingency constraint derivatives
                // Eigen::Vector2d obs_j_contingency_constr =
                //     get_contingency_avoidance_constr(x.row(k), obs_j_pred_k,
                //     obj_variances[j].row(k));
                // TODO -(lxl) add contigency term derivatives
                //  auto [obs_j_front_contingency_constr_over_x,
                //  obs_j_rear_contingency_constr_over_x] =
                //      get_obstacle_contingency_avoidance_constr_derivatives(
                //          x.row(k), obs_j_pred_k, obj_variances[j].row(k),
                //          obs_j_contingency_constr);
                //  auto [obs_j_front_contingency_barrier_over_x,
                //  obs_j_front_contingency_barrier_over_xx] =
                //      exp_barrier_derivative_and_Hessian(obs_j_contingency_constr[0],
                //                                         obs_j_front_contingency_constr_over_x,
                //                                         obstacle_exp_q1, obstacle_exp_q2);
                //  auto [obs_j_rear_contingency_barrier_over_x,
                //  obs_j_rear_contingency_barrier_over_xx]
                //  =
                //      exp_barrier_derivative_and_Hessian(obs_j_contingency_constr[1],
                //                                         obs_j_rear_contingency_constr_over_x,
                //                                         obstacle_exp_q1, obstacle_exp_q2);
                //  Eigen::VectorXd obs_j_front_contingency_barrier_over_x,
                //      obs_j_rear_contingency_barrier_over_x;
                //  Eigen::MatrixX4d obs_j_front_contingency_barrier_over_xx,
                //      obs_j_rear_contingency_barrier_over_xx;
                l_x_barrier.row(k) +=
                    (obs_j_front_barrier_over_x + obs_j_rear_barrier_over_x);  //.transpose()
                l_xx_barrier.block(4 * k, 0, 4, 4) +=
                    (obs_j_front_barrier_over_xx + obs_j_rear_barrier_over_xx);
            }
        }
        l_u = l_u_prime + l_u_barrier;
        l_uu = l_uu_prime + l_uu_barrier;
        l_x = l_x_prime + l_x_barrier;
        l_xx = l_xx_prime + l_xx_barrier;
    }
    Eigen::Vector2d delta_V = {0, 0};
    // N*[2,2]*[2,4]
    Eigen::MatrixX4d K = Eigen::MatrixX4d::Zero(N * nu, nx);
    // N* [2,2]*[2,1]
    Eigen::MatrixX2d d = Eigen::MatrixX2d::Zero(N, nu);

    // init P_i as df_dx for i=N
    Eigen::Vector4d V_x = l_x.bottomRows(1).transpose();
    Eigen::Matrix4d V_xx = l_xx.bottomRows(4);
    // double debug_cost_time4 = debug_solve_time.toc() * 1000;
    // ADEBUG << "debug_cost_time4: " << debug_cost_time4 << " ms";
    for (int i = N - 1; i >= 0; --i) {
        // Q terms
        Eigen::Vector4d Q_x =
            l_x.row(i).transpose() + df_dx.block(nx * i, 0, nx, nx).transpose() * V_x;
        Eigen::Vector2d Q_u =
            l_u.row(i).transpose() + df_du.block(nx * i, 0, nx, nu).transpose() * V_x;
        Eigen::Matrix2d Q_uu =
            l_uu.block(i * nu, 0, nu, nu) +
            df_du.block(nx * i, 0, nx, nu).transpose() * V_xx * df_du.block(nx * i, 0, nx, nu) +
            lamb * Eigen::Matrix2d::Identity();  // add identity to regularization.
        Eigen::Matrix4d Q_xx =
            l_xx.block(i * nx, 0, nx, nx) +
            df_dx.block(nx * i, 0, nx, nx).transpose() * V_xx * df_dx.block(nx * i, 0, nx, nx);
        Eigen::Matrix<double, 2, 4> Q_ux =
            l_ux.block(nu * i, 0, nu, nx) +
            df_du.block(nx * i, 0, nx, nu).transpose() * V_xx * df_dx.block(nx * i, 0, nx, nx);
        Eigen::LLT<Eigen::MatrixXd> llt_quu(Q_uu);
        if (llt_quu.info() == Eigen::NumericalIssue) {
            current_solve_status = LQRSolveStatus::BACKWARD_PASS_FAIL;
            return std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d, Eigen::Vector2d>(d, K, delta_V);
        }
        Eigen::Matrix2d Q_uu_inv = Q_uu.inverse();
        d.row(i) = -Q_uu_inv * Q_u;
        K.block(nu * i, 0, nu, nx) = -Q_uu_inv * Q_ux;
        V_x = Q_x + K.block(nu * i, 0, nu, nx).transpose() * Q_uu * d.row(i).transpose() +
              Q_ux.transpose() * d.row(i).transpose() +
              K.block(nu * i, 0, nu, nx).transpose() * Q_u;
        V_xx = Q_xx + K.block(nu * i, 0, nu, nx).transpose() * Q_uu * K.block(nu * i, 0, nu, nx) +
               Q_ux.transpose() * K.block(nu * i, 0, nu, nx) +
               K.block(nu * i, 0, nu, nx).transpose() * Q_ux;

        // expected cost reduction
        delta_V[0] += (0.5 * d.row(i) * Q_uu * d.row(i).transpose())(0, 0);
        delta_V[1] += (d.row(i) * Q_u)(0, 0);
    }
    // double debug_cost_time5 = debug_solve_time.toc() * 1000;
    // ADEBUG << "debug_cost_time5: " << debug_cost_time5 << " ms";
    return std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d, Eigen::Vector2d>(d, K, delta_V);
}

std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> CIlqrSLTPlanner::forward_pass(
    Eigen::MatrixX2d u, Eigen::MatrixX4d x, Eigen::MatrixX2d d, Eigen::MatrixX4d K, double alpha) {
    Eigen::MatrixX2d new_u = Eigen::MatrixX2d::Zero(N, nu);
    Eigen::MatrixX4d new_x = Eigen::MatrixX4d::Zero(N + 1, nx);
    new_x.row(0) = x.row(0);

    for (uint32_t i = 0; i < N; ++i) {
        Eigen::Vector2d new_u_i =
            u.row(i).transpose() +
            K.block(nu * i, 0, nu, nx) * (new_x.row(i) - x.row(i)).transpose() +
            alpha * d.row(i).transpose();
        new_u.row(i) = new_u_i;
        new_x.row(i + 1) =
            kinematic_propagate(new_x.row(i), new_u_i, dt, wheelbase, reference_point);
    }
    return std::tuple(new_u, new_x);
}

std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d, double> CIlqrSLTPlanner::iter_step(
    const Eigen::MatrixX2d& u, const Eigen::MatrixX4d& x, double lamb,
    const ReferenceLine& ref_waypoints, double ref_velo,
    const std::vector<std::vector<Pose>>& obs_preds, const Eigen::Vector2d& road_borders,
    bool& effective_flag) {
    using namespace utils;
    utils::TicToc backward_solve_time;

    double ori_cost = get_total_cost(u, x, ref_waypoints, ref_velo, obs_preds, road_borders);
    double get_total_cost_time = backward_solve_time.toc() * 1000;
    ADEBUG << "get_total_cost_time: " << get_total_cost_time << " ms";
    // backward pass
    auto [d, K, delta_item] =
        backward_pass(u, x, lamb, ref_waypoints, ref_velo, obs_preds, road_borders);
    double backward_cost_time = backward_solve_time.toc() * 1000;
    ADEBUG << "backward_cost_time: " << backward_cost_time << " ms";
    if (current_solve_status == LQRSolveStatus::BACKWARD_PASS_FAIL) {
        return std::make_tuple(u, x, ori_cost);
    }

    double new_J = std::numeric_limits<double>::max();
    Eigen::MatrixX2d new_u = Eigen::MatrixX2d::Zero(N, nu);
    Eigen::MatrixX4d new_x = Eigen::MatrixX4d::Zero(N + 1, nx);
    effective_flag = false;

    for (double alpha = 1.0; alpha > 1e-3; alpha *= alpha_decay) {
        utils::TicToc forward_solve_time;
        // forward pass
        std::tie(new_u, new_x) = forward_pass(u, x, d, K, alpha);
        new_J = get_total_cost(new_u, new_x, ref_waypoints, ref_velo, obs_preds, road_borders);
        double forward_cost_time = forward_solve_time.toc() * 1000;
        ADEBUG << "forward_cost_time: " << forward_cost_time << " ms";
        // finish condition:
        const double actual_cost_decay = ori_cost - new_J;
        // ADEBUG << "new_J: " << new_J << ", actual_cost_decay: " << actual_cost_decay;
        if (std::fabs(alpha - 1.0) < EPS && std::fabs(actual_cost_decay) < convergence_threshold) {
            current_solve_status = LQRSolveStatus::CONVERGED;
            return std::make_tuple(new_u, new_x, new_J);
        }
        double approx_cost_decay = -(alpha * alpha * delta_item[0] + alpha * delta_item[1]);
        ADEBUG << "actual_cost_decay: " << actual_cost_decay
               << ", approx_cost_decay: " << approx_cost_decay << "alpha: " << alpha;
        if (actual_cost_decay > 0.0 &&
            (approx_cost_decay < 0.0 ||
             actual_cost_decay / approx_cost_decay > accept_step_threshold)) {
            if (std::fabs(alpha - 1.0) > EPS) {
                current_solve_status = LQRSolveStatus::FORWARD_PASS_SMALL_STEP;
            }
            effective_flag = true;
            return std::make_tuple(new_u, new_x, new_J);
        }
    }
    if (!effective_flag)
        ;
    alm_mu = alm_mu_next;
    alm_rho = std::min((1 + alm_gamma) * alm_rho, max_rho);
    current_solve_status = LQRSolveStatus::FORWARD_PASS_FAIL;
    return std::make_tuple(new_u, new_x, new_J);
}

void CIlqrSLTPlanner::planLoop() {
    PoseTraj plan_traj_plan;
    CtrlTrajetory ctrl_traj_plan;
    // TODO - (lxl) add slt plan algorithm here !
    // NOTE - (lxl) first of all, single hybrid a*
    auto x_ori = Scenario::Instance()->EgoVeh().VehState().x();
    auto y_ori = Scenario::Instance()->EgoVeh().VehState().y();
    auto heading_ori = Scenario::Instance()->EgoVeh().VehState().heading();
    auto vnorm_ori = Scenario::Instance()->EgoVeh().VehState().vnorm();
    int t_init = 0;
    Eigen::Vector4d ego_state = {x_ori, y_ori, vnorm_ori, heading_ori};
    ADEBUG << "x_ori: " << x_ori << " y_ori: " << y_ori << " heading_ori: " << heading_ori
           << " vnorm_ori: " << vnorm_ori;
    Eigen::Vector2d road_borders;
    road_borders << 7.2, -1.8;
    // center_lines = Scenario::Instance()->EgoVeh().GetCenterLines();
    std::vector<PoseTraj> obstalce_pred_traj;
    obstalce_pred_traj.push_back(Scenario::Instance()->Veh1().PredTraj());
    obstalce_pred_traj.push_back(Scenario::Instance()->Veh2().PredTraj());
    for (auto&& ele : obstalce_pred_traj) {
        ADEBUG << "obstalce_pred_traj pt: ";
        for (auto sec_ele : ele)
            ADEBUG << "x: " << std::get<0>(sec_ele) << "y: " << std::get<1>(sec_ele)
                   << "heading: " << std::get<3>(sec_ele);
    }
    auto [new_u, new_x] =
        solve(ego_state, Scenario::Instance()->reference_line(),
              Scenario::Instance()->EgoVeh().vref(), obstalce_pred_traj, road_borders);

    for (int i = 0; i < new_x.rows(); ++i) {
        double t = dt * i;
        // ADEBUG << "backtrace pt time: " << t;
        plan_traj_plan.push_back(Pose{new_x(i, 0), new_x(i, 1), new_x(i, 2), new_x(i, 3)});
    }
    // ADEBUG << "new_x.rows(): " << new_x.rows();
    // ADEBUG << "new_u.rows(): " << new_u.rows();
    assert(new_x.rows() == new_u.rows() + 1);
    for (int i = 0; i < new_x.rows(); ++i) {
        double t = dt * i;
        ctrl_traj_plan.push_back(TrajPoint{new_x(i, 0), new_x(i, 1), new_x(i, 2), new_x(i, 3), t,
                                           (i < new_u.rows() ? new_u(i, 0) : 0),
                                           (i < new_u.rows() ? new_u(i, 1) : 0)});
        AINFO << "x: " << new_x(i, 0) << " y: " << new_x(i, 1) << " v: " << new_x(i, 2)
              << " heading: " << new_x(i, 3) << " acc: " << (i < new_u.rows() ? new_u(i, 0) : 0)
              << " stl: " << (i < new_u.rows() ? new_u(i, 1) : 0);
    }
    Scenario::Instance()->MutableEgoVeh().MutableDebugMsg().cilqr_his_traj.clear();
    for (int i = 0; i < iter_history.size(); ++i) {
        auto& [his_u, his_x, his_cost] = iter_history[i];
        PoseTraj his_traj;
        for (int j = 0; j < his_x.rows(); ++j) {
            his_traj.push_back(Pose{his_x(j, 0), his_x(j, 1), his_x(j, 2), his_x(j, 3)});
        }
        AWARN << "iter " << i << " cost: " << his_cost;
        Scenario::Instance()->MutableEgoVeh().MutableDebugMsg().cilqr_his_traj.push_back(his_traj);
    }

    ADEBUG << "Found path size is : " << plan_traj_plan.size();
    ADEBUG << "backtrace end !!!";
    Scenario::Instance()->MutableEgoVeh().MutablePlanTraj() = plan_traj_plan;

    // ANCHOR - debug:
    ADEBUG << "backtrace pt: ";
    for (int i = 0; i < Scenario::Instance()->EgoVeh().PlanTraj().size(); ++i) {
        ADEBUG << "x: " << std::get<0>(Scenario::Instance()->EgoVeh().PlanTraj().at(i))
               << "y: " << std::get<1>(Scenario::Instance()->EgoVeh().PlanTraj().at(i))
               << "v: " << std::get<2>(Scenario::Instance()->EgoVeh().PlanTraj().at(i))
               << "heading: " << std::get<3>(Scenario::Instance()->EgoVeh().PlanTraj().at(i));
    }
}

std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d> CIlqrSLTPlanner::solve(
    const Eigen::Vector4d& x0, const ReferenceLine& ref_waypoints, double ref_velo,
    const std::vector<std::vector<Pose>>& obs_preds, const Eigen::Vector2d& road_borders) {
    // only use barrier function
    current_solve_status = LQRSolveStatus::RUNNING;
    Eigen::MatrixX2d u;
    Eigen::MatrixX4d x;
    // TODO - use proper initial solution to initilize
    if (!is_first_solve && use_last_solution) {
        std::tie(u, x) = get_init_traj_increment(x0);
    } else {
        std::tie(u, x) = get_init_traj(x0);
        is_first_solve = false;
    }
    // AWARN << "init u: " << u;
    // AWARN << "init x: " << x;

    //NOTE - k1*u^2+ k2*l^2 +k3*v^2+\
    k*exp(a-amax)+k*exp(amin-a)+k*exp(v-vmax)+k*exp(vmin-v)+k*exp(l-lmax)+k*exp(lmin-l) +\
    k*exp(1-(x_pro/a)^2-(y_pro/b)^2)
    // b.t.w x_pro is pt project on direction of epllipse length axies, equals to vector  to
    // epllipse center *

    double J = get_total_cost(u, x, ref_waypoints, ref_velo, obs_preds, road_borders);
    double lamb = init_lamb;
    double delta = 0;
    utils::TicToc solve_time;
    bool is_exceed_max_itr = true;
    bool iter_effective_flag = false;
    // std::vector<std::tuple<Eigen::MatrixX2d, Eigen::MatrixX4d>> iter_history;
    iter_history.clear();
    size_t output_iter_num = 0;
    for (uint32_t itr = 0; itr < max_iter; ++itr) {
        ADEBUG << "ilqr iter num is: " << itr;
        ADEBUG << "output_iter_num: " << output_iter_num;
        auto [new_u, new_x, new_J] = iter_step(u, x, lamb, ref_waypoints, ref_velo, obs_preds,
                                               road_borders, iter_effective_flag);
        // for (auto ele : ref_waypoints.x()) ADEBUG << "ref x:" << ele;
        // for (auto ele : ref_waypoints.y()) ADEBUG << "ref y:" << ele;
        // for (auto ele : ref_waypoints.yaw()) ADEBUG << "ref yaw:" << ele;
        // ADEBUG << "ref v:\n" << ref_velo;
        // ADEBUG << "new_u:\n" << new_u;
        // ADEBUG << "new_x:\n" << new_x;
        if (iter_effective_flag) {
            x = new_x;
            u = new_u;
            iter_history.push_back(std::make_tuple(u, x, new_J));
            ++output_iter_num;
        }

        if (current_solve_status == LQRSolveStatus::BACKWARD_PASS_FAIL ||
            current_solve_status == LQRSolveStatus::FORWARD_PASS_FAIL) {
            ADEBUG << "fail once";
            lamb = std::max(lamb_amplify, lamb * lamb_amplify);
        } else if (current_solve_status == LQRSolveStatus::RUNNING) {
            lamb *= lamb_decay;
        }

        if (lamb > max_lamb) {
            is_exceed_max_itr = false;
            break;
        } else if (current_solve_status == LQRSolveStatus::CONVERGED) {
            is_exceed_max_itr = false;
            break;
        }
    }
    last_solve_u = u;
    if (is_exceed_max_itr) {
        AWARN << "beyond max iter times";
    }
    double solve_cost_time = solve_time.toc() * 1000;
    AWARN << "SLT ILQR solve time cost is: " << solve_cost_time << " ms";
    return std::make_tuple(u, x);
}

}  // namespace slt_plan
