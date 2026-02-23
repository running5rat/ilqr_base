#pragma once

#include "Eigen/Dense"
#include "array"
#include "global_config.h"
#include "iostream"
#include "vector"

#include <cmath>
#include <string>
namespace slt_plan {

// x,y,z,theta
typedef std::array<double, 3> Pos;
typedef std::array<double, 4> Pose;
class ReferenceLine {
  public:
    ReferenceLine() = default;
    // ReferenceLine(std::vector<double> _x, std::vector<double> _y, double width = 0,
    //               double accuracy = 0.1);
    ~ReferenceLine() {}

    Eigen::Vector3d calc_position(double cur_s);

  public:
    size_t size() const { return x_.size(); }
    const std::vector<double> x() const { return x_; };
    const std::vector<double> y() const { return y_; };
    const std::vector<double> yaw() const { return yaw_; };
    std::vector<double>& mutable_x() { return x_; };
    std::vector<double>& mutable_y() { return y_; };
    std::vector<double>& mutable_yaw() { return yaw_; };
    void set_x(const std::vector<double> x_in) { x_ = x_in; };
    void set_y(const std::vector<double> y_in) { y_ = y_in; };
    void set_yaw(const std::vector<double> yaw_in) { yaw_ = yaw_in; };

  private:
    // double length() const { return spline.s.back(); }
    std::vector<double> x_;
    std::vector<double> y_;
    std::vector<double> yaw_;
    std::vector<double> longitude_;
    // CubicSpline2D spline;
    double delta_s;
    double delta_d;
};
// NOTE - Sample based method using discrete state.
class DiscreteState {
  public:
    DiscreteState() = default;
    DiscreteState(long long x_in, long long y_in, long long z_in, long long heading_in,
                  long long vnorm_in, long long t_in)
        : x_(x_in), y_(y_in), z_(z_in), heading_(heading_in), vnorm_(vnorm_in), t_(t_in) {
              // vz_ = 0;
          };
    ~DiscreteState() = default;
    void setX(long long int x_in) { x_ = x_in; }
    void setY(long long int y_in) { y_ = y_in; }
    void setZ(long long int z_in) { z_ = z_in; }
    void setHeading(long long int heading_in) { heading_ = heading_in; }
    void setVNorm(long long vnorm_in) { vnorm_ = vnorm_in; }
    // void setVx(long long int vx_in) {vx_ = vx_in;}
    // void setVy(long long int vy_in) {vy_ = vy_in;}
    // void setVz(long long int vz_in) {vz_ = vz_in;}
    // void setYawrate(long long int yawrate_in) {yawrate_ = yawrate_in;}
    void setT(long long int t_in) { t_ = t_in; }

    long long x() const { return x_; };
    long long y() const { return y_; };
    long long z() const { return z_; };
    long long heading() const { return heading_; }
    long long vnorm() const { return vnorm_; }
    // long long vx()const{return vx_;};
    // long long vy()const{return vy_;};
    // long long vz()const{return vz_;};
    // long long yawrate()const{return yawrate_;}
    long long t() const { return t_; }

    void setTime(long long t_in) { t_ = t_in; };
    static void c2D(const double c_num, long long& d_num, std::string type) {
        if (type == "x") d_num = std::round(c_num / x_resolution);
        if (type == "y") d_num = std::round(c_num / y_resolution);
        if (type == "z") d_num = std::round(c_num / z_resolution);
        if (type == "t") d_num = std::round(c_num / t_resolution);
        if (type == "heading") d_num = std::round(c_num / heading_resolution);
        if (type == "vnorm") d_num = std::round(c_num / vnorm_resolution);
        // if(type == "vy")
        //     d_num = std::round(c_num / vy_resolution);
        // if(type == "vz")
        //     d_num = std::round(c_num / vz_resolution);
        // if(type == "yawrate")
        //     d_num = std::round(c_num / yawrate_resolution);
    }
    static void d2C(const long long d_num, double& c_num, std::string type) {
        if (type == "x") c_num = d_num * x_resolution;
        if (type == "y") c_num = d_num * y_resolution;
        if (type == "z") c_num = d_num * z_resolution;
        if (type == "t") c_num = d_num * t_resolution;
        if (type == "heading") c_num = d_num * heading_resolution;
        if (type == "vnorm") c_num = d_num * vnorm_resolution;
        // if(type == "vy")
        //     c_num = d_num * vy_resolution;
        // if(type == "vz")
        //     c_num = d_num * vz_resolution;
        // if(type == "yawrate")
        //     c_num = d_num * yawrate_resolution;
    }

  private:
    long long x_, y_, z_, t_, heading_;
    long long vnorm_;
    // long long vx_, vy_, vz_;//, yawrate_
    static constexpr double x_resolution = 0.5;
    static constexpr double y_resolution = 0.5;
    static constexpr double z_resolution = 0.5;
    static constexpr double t_resolution = 0.1;

    static constexpr double vnorm_resolution = 0.2;
    // static constexpr double vy_resolution = 0.2;
    // static constexpr double vz_resolution = 0.2;
    // static constexpr double yawrate_resolution = 0.1;
    // NOTE - heading range is 0:pi, in rad.
    static constexpr double heading_resolution = 3.14159265358979323846 / 180;
};
typedef std::vector<Pos> Traj;
typedef std::vector<Pose> PoseTraj;
class TestFunction {
  public:
    TestFunction() = default;
};
class State {
  public:
    State() = default;
    State(double x_in, double y_in, double heading_in, double vnorm_in)
        : x_(x_in), y_(y_in), heading_(heading_in), vnorm_(vnorm_in) {};
    ~State() = default;
    void setX(const double& x_in) { x_ = x_in; }
    void setY(const double& y_in) { y_ = y_in; }
    void setHeading(const double& heading_in) { heading_ = heading_in; }
    void setVNorm(const double& vnorm_in) { vnorm_ = vnorm_in; }

    double x() const { return x_; }
    double y() const { return y_; }
    double heading() const { return heading_; }
    double vnorm() const { return vnorm_; }

  private:
    double x_ = 0, y_ = 0, heading_ = 0, vnorm_ = 0;
};
class TrajPoint {
  public:
    TrajPoint() = default;
    TrajPoint(double x_in, double y_in, double heading_in, double vnorm_in, double t_in,
              double acc_in, double stl_in)
        : x_(x_in),
          y_(y_in),
          heading_(heading_in),
          vnorm_(vnorm_in),
          t_(t_in),
          acc_(acc_in),
          stl_(stl_in) {};
    ~TrajPoint() = default;
    void setX(const double& x_in) { x_ = x_in; }
    void setY(const double& y_in) { y_ = y_in; }
    void setHeading(const double& heading_in) { heading_ = heading_in; }
    void setVNorm(const double& vnorm_in) { vnorm_ = vnorm_in; }
    void setT(const double& t_in) { t_ = t_in; }
    void setAcc(const double& acc_in) { acc_ = acc_in; }
    void setStl(const double& stl_in) { stl_ = stl_in; }

    double x() const { return x_; }
    double y() const { return y_; }
    double heading() const { return heading_; }
    double vnorm() const { return vnorm_; }
    double t() const { return t_; }
    double acc() const { return acc_; }
    double stl() const { return stl_; }

  private:
    double x_ = 0, y_ = 0, heading_ = 0, vnorm_ = 0, t_ = 0, acc_ = 0, stl_ = 0;
};
class CtrlTrajetory {
  public:
    CtrlTrajetory() = default;
    ~CtrlTrajetory() = default;
    void clear() { traj_.clear(); }
    void push_back(const TrajPoint& pos_in) { traj_.push_back(pos_in); }
    size_t size() const { return traj_.size(); }
    void resize(size_t num) { return traj_.resize(num); }
    const TrajPoint at(const size_t index) const { return traj_.at(index); }
    std::vector<TrajPoint>& mutable_traj() { return traj_; }

  private:
    std::vector<TrajPoint> traj_;
};

class Vehicle {
  public:
    struct PlanningDebug {
        std::vector<PoseTraj> cilqr_his_traj;
    };

    Vehicle() = default;
    ~Vehicle() = default;
    void printPredTraj() {
        for (auto& ele : pred_traj_)
            std::cout << " {t: " << ele.at(2) << ",x: " << ele.at(0) << ",y: " << ele.at(1) << "} ";
    };
    const State VehState() const { return veh_state_; }
    const PoseTraj PredTraj() const { return pred_traj_; }
    const PoseTraj PlanTraj() const { return plan_traj_; }
    const PlanningDebug debug_msg() const { return debug_msg_; }
    double vref() const { return v_ref_; }
    State& MutableVehState() { return veh_state_; }
    PoseTraj& MutablePredTraj() { return pred_traj_; }
    PoseTraj& MutablePlanTraj() { return plan_traj_; }
    PlanningDebug& MutableDebugMsg() { return debug_msg_; }
    void SetVehState(const State state_in) { veh_state_ = state_in; }
    void SetPredTraj(const PoseTraj pred_traj_in) { pred_traj_ = pred_traj_in; }
    void SetPlanTraj(const PoseTraj plan_traj_in) { plan_traj_ = plan_traj_in; }
    void setVRef(const double& v_ref_in) { v_ref_ = v_ref_in; }
    const double length() const { return length_; }
    const double width() const { return width_; }
    void SetBoxSize(double length, double width) {
        width_ = width;
        length_ = length;
    }
    void SetDebugMsg(const PlanningDebug debug_msg_in) { debug_msg_ = debug_msg_in; }

  private:
    double width_ = 2.0;
    double length_ = 4.5;
    State veh_state_;
    double v_ref_ = 10;
    PoseTraj pred_traj_;
    PoseTraj plan_traj_;
    CtrlTrajetory traj_;
    PlanningDebug debug_msg_;
};

class Scenario {
  public:
    static Scenario* Instance() {
        if (internal_ == nullptr) internal_ = new Scenario();
        return internal_;
    }

  private:
    Scenario() {};
    static Scenario* internal_;

    Vehicle ego_veh_;
    Vehicle veh1_;
    Vehicle veh2_;
    ReferenceLine reference_line_;
    Traj boundary_left_;
    Traj boundary_right_;

  public:
    ~Scenario() { delete internal_; }
    void clear() {
        ego_veh_ = Vehicle();
        veh1_ = Vehicle();
        veh2_ = Vehicle();
        // reference_line_.clear();
        boundary_left_.clear();
        boundary_right_.clear();
    }
    friend void genScen(GlobalConfig* config);
    const Vehicle EgoVeh() const { return ego_veh_; }
    const Vehicle Veh1() const { return veh1_; }
    const Vehicle Veh2() const { return veh2_; }
    const ::slt_plan::ReferenceLine reference_line() const { return reference_line_; }
    const Traj boundary_left() const { return boundary_left_; }
    const Traj boundary_right() const { return boundary_right_; }

    Vehicle& MutableEgoVeh() { return ego_veh_; }
    Vehicle& MutableVeh1() { return veh1_; }
    Vehicle& MutableVeh2() { return veh2_; }
    ::slt_plan::ReferenceLine& MutableReferenceLine() { return reference_line_; }
    Traj& MutableBoundaryLeft() { return boundary_left_; }
    Traj& MutableBoundaryRight() { return boundary_right_; }

    void SetEgoVeh(Vehicle ego_veh_in) { ego_veh_ = ego_veh_in; }
    void SetVeh1(Vehicle veh1_in) { veh1_ = veh1_in; }
    void SetVeh2(Vehicle veh2_in) { veh2_ = veh2_in; }
    void SetReferenceLine(::slt_plan::ReferenceLine reference_line_in) {
        reference_line_ = reference_line_in;
    }
    void SetBoundaryLeft(Traj boundary_left_in) { boundary_left_ = boundary_left_in; }
    void SetBoundaryRight(Traj boundary_right_in) { boundary_right_ = boundary_right_in; }
};

struct VehConfig {
    double x_vel_mps = 10, y_vel_mps = 1.8, t_interval_s = 0.1;
};

void genScen(GlobalConfig* config);
}  // namespace slt_plan