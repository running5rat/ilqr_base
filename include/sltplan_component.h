/*
 * Copyright (c) 2023 by rhino.auto. , All Rights Reserved.
 * @Author: ziyang.meng ziyang.meng@rhino.auto
 * @Date: 2023-08-31 11:44:25
 *
 */

#pragma once

#include "gaea/component/component.h"
#include "gaea/gaea.h"

#include <memory>

// #include "localization/proto/map_service_config.pb.h"
#include "rina_messages/msgs/foxglove/CompressedImage.pb.h"
#include "rina_messages/msgs/localization/asensing_rtk.pb.h"
#include "rina_messages/msgs/perception/perception_obstacle.pb.h"
#include "rina_messages/msgs/perception/perception_road.pb.h"
#include "rina_messages/msgs/world_model/world_model.pb.h"

// #include "slam_common/calib/calibration.h"
#include "include/foxglove/foxglove_server.h"
// #include "slam_common/io/data_parser_rhino.h"

// #include "hx_slam_core/pose_service/pose_service.h"

#include "gaea/component/timer_component.h"
#include "include/scenario.h"
#include "include/slt_planner.h"
#include "include/sltplan_viz_interface.h"
namespace fg_msg = ::foxglove;

namespace slt_plan {

class SLTPlanTestComponent : public SLTPlanVizInterface, public ::rina::gaea::TimerComponent {
  public:
    // using HDAirMsg = SELECTED_MAP;
    // using SDMapMsg = rina::sdmap::NewSDMap;
    // using PercMsg = rina::perception::PerceptionRoad;
    // using ObsMsg = rina::perception::PerceptionObstacles;
    // using WorldModel = rina::wm::WorldModel;
    // using ManualMap = rina::localization::ManualMapProto;

    bool Init() override;

    bool Proc() override;

  private:
    // void perceptionRoadCallback(const std::shared_ptr<PercMsg>& perc_msg);

    // void perceptionObstaclesCallback(const std::shared_ptr<ObsMsg>& perc_msg);

    // void worldModelCallback(const std::shared_ptr<WorldModel>& perc_msg);

    // void sdmapCallback(const std::shared_ptr<SDMapMsg>& sdmap_msg);

    // void manualMapCallback(const std::shared_ptr<ManualMap>& manual_map_msg);

    // rina::localization::MapServiceCfg comp_cfg_;
    std::unique_ptr<foxglove::FoxgloveServer> foxglove_server_;
    std::shared_ptr<SLTPlanner> planner;
    // Scenario scenario_;
    bool solution_status = false;
    // std::unique_ptr<PoseService> pose_service_;
    // std::unique_ptr<slt_plan::CalibrationManager> ptr_calib_manager_;

    // std::atomic_bool gps_start_set_{false};
    // std::atomic_bool adapt_region_set_{false};
    // kinematics::Transformation3 gps_start_pose_{kinematics::Transformation3::getIdentity()};

    // bool pubImage(const Time& t_usec);
    // bool kPubImg_;
    // PlanningConfig config_;
};

GAEA_REGISTER_COMPONENT(SLTPlanTestComponent);
}  // namespace slt_plan