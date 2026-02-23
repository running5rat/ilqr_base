#include "gaea/common/log.h"
#include "include/scenario.h"
using namespace std;

namespace slt_plan {

class Config {
  public:
    static Config* Instance() {
        if (internal_ == nullptr) internal_ = new Config();
        return internal_;
    }

  private:
    static Config* internal_;
    Config() {
        ego_config_.x_vel_mps = 10;
        ego_config_.y_vel_mps = 0.;

        veh_config_.resize(2);

        veh_config_.at(0).x_vel_mps = 0.;
        veh_config_.at(0).y_vel_mps = 0.;

        veh_config_.at(1).x_vel_mps = -10;
        veh_config_.at(1).y_vel_mps = 0;
    };

  public:
    VehConfig ego_config_;
    std::vector<VehConfig> veh_config_;
};

void genScen(GlobalConfig* config) {
    // Scenario scenario_;
    constexpr int range_ = 100;

    vector<double> x_array_, y_array_, t_array_;

    constexpr double veh1_pos_x = 15, veh1_pos_y = -1;
    constexpr double veh2_pos_x = 20, veh2_pos_y = 3;

    auto func = [](vector<double> x_array_, vector<double> y_array_, vector<double> t_array_,
                   PoseTraj& tgt_traj_, double veh_pos_x, double veh_pos_y) -> void {
        for (int i = 0; i < range_; ++i) {
            tgt_traj_.push_back(
                {veh_pos_x + x_array_.at(i), veh_pos_y + y_array_.at(i), t_array_.at(i), 0});
        };
        for (int i = 1; i < range_; ++i)
            tgt_traj_.at(i).at(3) = atan2(tgt_traj_.at(i).at(1) - tgt_traj_.at(i - 1).at(1),
                                          tgt_traj_.at(i).at(0) - tgt_traj_.at(i - 1).at(0));
    };
    // veh1
    x_array_.clear();
    y_array_.clear();
    t_array_.clear();

    for (int i = 0; i < range_; ++i) {
        x_array_.push_back(i * Config::Instance()->veh_config_.at(0).x_vel_mps *
                           Config::Instance()->veh_config_.at(0).t_interval_s);
        y_array_.push_back(i * Config::Instance()->veh_config_.at(0).y_vel_mps *
                           Config::Instance()->veh_config_.at(0).t_interval_s);
        t_array_.push_back(i * Config::Instance()->veh_config_.at(0).t_interval_s);
    };
    // AINFO<<Config::Instance()->veh_config_.at(0).x_vel_mps 16
    // Config::Instance()->veh_config_.at(0).t_interval_s;
    const double length = config->get_config<double>("vehicle/length");
    const double width = config->get_config<double>("vehicle/width");

    Scenario::Instance()->MutableVeh1().SetBoxSize(length, width);
    Scenario::Instance()->MutableVeh1().MutablePredTraj().clear();
    func(x_array_, y_array_, t_array_, Scenario::Instance()->MutableVeh1().MutablePredTraj(),
         veh1_pos_x, veh1_pos_y);

    // veh2
    x_array_.clear();
    y_array_.clear();
    t_array_.clear();

    for (int i = 0; i < range_; ++i) {
        x_array_.push_back(i * Config::Instance()->veh_config_.at(1).x_vel_mps *
                           Config::Instance()->veh_config_.at(1).t_interval_s);
        y_array_.push_back(i * Config::Instance()->veh_config_.at(1).y_vel_mps *
                           Config::Instance()->veh_config_.at(1).t_interval_s);
        t_array_.push_back(i * Config::Instance()->veh_config_.at(1).t_interval_s);
    };
    // AINFO<<Config::Instance()->veh_config_.at(1).x_vel_mps *
    // Config::Instance()->veh_config_.at(1).t_interval_s;
    // AINFO<<Config::Instance()->veh_config_.at(1).y_vel_mps *
    // Config::Instance()->veh_config_.at(1).t_interval_s;
    Scenario::Instance()->MutableVeh2().SetBoxSize(length, width);
    Scenario::Instance()->MutableVeh2().MutablePredTraj().clear();
    func(x_array_, y_array_, t_array_, Scenario::Instance()->MutableVeh2().MutablePredTraj(),
         veh2_pos_x, veh2_pos_y);

    // Scenario::Instance()->veh1.pred_traj_.assign({{1,2,3},{1,2,3}});
    // ANCHOR - Switch on showing scenario pred traj of od.
    // Scenario::Instance()->veh1.printPredTraj();
    // Scenario::Instance()->veh2.printPredTraj();

    Scenario::Instance()->MutableEgoVeh().MutablePlanTraj().resize(1);

    State ego_state;
    ego_state.setX(0);
    ego_state.setY(0);
    ego_state.setHeading(0);
    ego_state.setVNorm(2);
    Scenario::Instance()->MutableEgoVeh().SetVehState(ego_state);
    Scenario::Instance()->MutableEgoVeh().setVRef(10);
    constexpr int N = 100;
    Scenario::Instance()->MutableReferenceLine().mutable_x().resize(N);
    Scenario::Instance()->MutableReferenceLine().mutable_y().resize(N);
    Scenario::Instance()->MutableReferenceLine().mutable_yaw().resize(N);

    for (int i = 0; i < N; ++i) {
        Scenario::Instance()->MutableReferenceLine().mutable_x()[i] = i * 0.1;
        Scenario::Instance()->MutableReferenceLine().mutable_y()[i] = 0;
        Scenario::Instance()->MutableReferenceLine().mutable_yaw()[i] = 0;
    };
}
Config* Config::internal_ = nullptr;
Scenario* Scenario::internal_ = nullptr;

}  // namespace slt_plan
