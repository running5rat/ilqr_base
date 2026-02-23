/*
 * Copyright (c) 2023 by rhino.auto. , All Rights Reserved.
 * @Author: ziyang.meng ziyang.meng@rhino.auto
 * @Date: 2023-08-31 11:44:56
 *
 */

#include "include/foxglove/convertor.h"

#include <chrono>
#include <ctime>
#include <iomanip>
// #include "slam_common/logging.h"
#include "gaea/common/log.h"
// #include "pose_service/adapt_base.h"

#include "include/sltplan_component.h"

// namespace fg = slt_plan::foxglove;
namespace fg_msg = ::foxglove;

namespace slt_plan {
bool SLTPlanTestComponent::Init() {
    // using rina::gaea::ComponentBase;
    AINFO << "SLTPlan::Init";
    // if (!ComponentBase::GetProtoConfig(&comp_cfg_)) {
    //     AERROR << "SLTPlanTestComponent::Init failed to get config";
    //     return false;
    // }

    int viz_port = 8765;
    foxglove_server_ = std::make_unique<foxglove::FoxgloveServer>(viz_port, "slt_plan_test");
    foxglove_server_->Run();

    // if (comp_cfg_.viz_debias()) {
    //   VINFO("Run rtkMessageCallback");
    //   pose_service_ = std::make_unique<slt_plan::PoseService>(node_, 10 * (kMinute /
    //   kMillisecond),
    //                                                          250, false, PoseSourceType::kRtk);
    // } else {
    //   VINFO("Run globalPoseCallBack");
    //   pose_service_ = std::make_unique<slt_plan::PoseService>(node_, 10 * (kMinute /
    //   kMillisecond),
    //                                                          250, false, PoseSourceType::kLoc);
    // }

    // const char* img_folder_path_char = std::getenv("CAMERA_IMAGE_FOLDER");
    // if (img_folder_path_char) {
    //   loadImgsName(img_folder_path_char);
    //   kPubImg_ = true;
    // } else {
    //   VWARN("there is no image folder");
    //   kPubImg_ = false;
    // }

    // ptr_calib_manager_ = std::make_unique<slt_plan::CalibrationManager>();
    // ptr_calib_manager_->ParseFromJson(pose_service_->calibPath());

    // this->node_->CreateReader<PercMsg>(
    //     comp_cfg_.perception_road_channel(),
    //     [this](const std::shared_ptr<PercMsg>& perc) { this->perceptionRoadCallback(perc); });

    // this->node_->CreateReader<ObsMsg>(
    //     comp_cfg_.perception_obstacle_channel(),
    //     [this](const std::shared_ptr<ObsMsg>& obs) { this->perceptionObstaclesCallback(obs); });

    // this->node_->CreateReader<WorldModel>(
    //     comp_cfg_.world_model_channel(),
    //     [this](const std::shared_ptr<WorldModel>& wm) { this->worldModelCallback(wm); });

    // this->node_->CreateReader<SDMapMsg>(
    //     comp_cfg_.sdmap_channel(),
    //     [this](const std::shared_ptr<SDMapMsg>& sdmap) { this->sdmapCallback(sdmap); });

    // this->node_->CreateReader<ManualMap>(
    //     comp_cfg_.manual_map_channel(),
    //     [this](const std::shared_ptr<ManualMap>& mm) { this->manualMapCallback(mm); });

    // hdmap_viz_.initHDMap(comp_cfg_.hdmap_viz_file());

    // planner = std::make_shared<HybridAStarSLTPlanner>(std::make_shared<Scenario>(scenario_));
    // TODO - add config ptr here. - FIXME -
    std::string config_path = "/project/hnoa/lxl_ws/conf/ilqr.yaml";

    GlobalConfig* config = GlobalConfig::get_instance(config_path);
    planner = std::make_shared<CIlqrSLTPlanner>(config);
    genScen(config);
    AINFO << "x: " << Scenario::Instance()->EgoVeh().VehState().x()
          << "y: " << Scenario::Instance()->EgoVeh().VehState().y();
    planner->init();
    return true;
}

bool SLTPlanTestComponent::Proc() {
    // if (!gps_start_set_.load()) {
    //   return false;
    // }
    // if (!pose_service_->getRegionInit()) {
    //   VWARN("Initializing region, please wait! Or manually set the region and map!");
    //   return true;
    // }
    // if (!adapt_region_set_.load()) {
    //   // TODO get enu_transformer from new poseSrv API
    //   std::pair<double, double> lat_lon;
    //   if (!pose_service_->getBase(lat_lon)) {
    //     AERROR << "get base failed ";
    //   }
    //   // auto [latitude, longitude, utm_zone] = getRegionInfo(pose_service_->getRegion());
    //   // VDEBUG("region: " << pose_service_->getRegion());
    //   // utm_zone_ = utm_zone;

    //   map_viz_enu_trans_ = ENUTransformer(lat_lon.first, lat_lon.second);
    //   adapt_region_set_.store(true);
    // }
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();

    const double cur_t_sec =
        std::chrono::duration_cast<std::chrono::duration<double>>(duration).count();
    // AINFO<<"cur_t_sec: "<<cur_t_sec;
    // static double cur_t_sec=0;
    // cur_t_sec+=0.1;
    const Time cur_t_usec = fromSeconds(cur_t_sec);
    // AINFO("hdair timestamp: " << cur_t_usec);

    // fg_msg::SceneUpdate hdair_dot_msg;
    // fg_msg::SceneUpdate hdair_link_msg;
    // fg_msg::SceneUpdate link_recovery_msg;
    fg_msg::SceneUpdate obs1_pred_msg;
    fg_msg::SceneUpdate obs2_pred_msg;
    fg_msg::SceneUpdate ego_plan_msg;
    std::vector<fg_msg::SceneUpdate> ego_paths_msg;
    ego_paths_msg.reserve(Scenario::Instance()->EgoVeh().debug_msg().cilqr_his_traj.size());
    // planner ;
    if (!solution_status) {
        AWARN << "Plan Loop Start !!!";
        planner->planLoop();
        solution_status = true;
        ADEBUG << "collision success num is: " << planner->collision_debug_success()
               << ", collision failure num is: " << planner->collision_debug_failure();
        AWARN << "Plan Loop End !!!";
    }

    // double length = Scenario::Instance()->EgoVeh().length();
    // double width = Scenario::Instance()->EgoVeh().width();
    // VINFO("hdair links size: " << hdair_msg->links_size());
    // fillHDAirLinkVizV2(cur_t_sec, hdair_msg, &hdair_link_msg, comp_cfg_.viz_debias());
    fillVehPredictionRegion(cur_t_sec, Scenario::Instance()->Veh1(), &obs1_pred_msg,
                            Scenario::Instance()->Veh1().width(),
                            Scenario::Instance()->Veh1().length());
    fillVehPredictionRegion(cur_t_sec, Scenario::Instance()->Veh2(), &obs2_pred_msg,
                            Scenario::Instance()->Veh1().width(),
                            Scenario::Instance()->Veh1().length());
    if (!Scenario::Instance()->EgoVeh().PlanTraj().empty())
        fillEgoPlanningRegion(cur_t_sec, Scenario::Instance()->EgoVeh(), &ego_plan_msg,
                              Scenario::Instance()->Veh1().width(),
                              Scenario::Instance()->Veh1().length());
    // AINFO<<"cilqr_his_traj size is :
    // "<<Scenario::Instance()->EgoVeh().debug_msg().cilqr_his_traj.size();
    for (size_t i = 0; i < Scenario::Instance()->EgoVeh().debug_msg().cilqr_his_traj.size(); ++i) {
        auto ego_path = Scenario::Instance()->EgoVeh().debug_msg().cilqr_his_traj[i];
        ::foxglove::SceneUpdate ego_path_msg;
        fillEgoPaths(cur_t_sec, ego_path, &ego_path_msg, i);
        ego_paths_msg.push_back(ego_path_msg);
    }
    // fillHDAirDotVizV2(cur_t_sec, hdair_msg, &hdair_dot_msg, comp_cfg_.viz_debias());
    // fillLinkRecoveryVizV2(cur_t_sec, hdair_msg, &link_recovery_msg, comp_cfg_.viz_debias());
    // AWARN<<"Send Msg Start. ";
    foxglove_server_->SendMessage("/sltplan/obs_pred1", cur_t_usec, obs1_pred_msg);
    foxglove_server_->SendMessage("/sltplan/obs_pred2", cur_t_usec, obs2_pred_msg);
    if (!Scenario::Instance()->EgoVeh().PlanTraj().empty())
        foxglove_server_->SendMessage("/sltplan/ego_plan", cur_t_usec, ego_plan_msg);
    // AINFO<<"ego_paths_msg size is : "<<ego_paths_msg.size();
    for (size_t i = 0; i < ego_paths_msg.size(); ++i) {
        // AINFO<<"debug_string: "<<"/sltplan/ego_plan_" + to_string(i);
        foxglove_server_->SendMessage("/sltplan/ego_plan_" + to_string(i), cur_t_usec,
                                      ego_paths_msg[i]);
    }
    // AWARN<<"Send Msg End. ";
    // foxglove_server_->SendMessage("/map_service/link_recovery", cur_t_usec, link_recovery_msg);

    // kinematics::Transformation3 veh_pose_enu;
    // pose_service_->poseEvaluator(cur_t_sec, veh_pose_enu);
    // hdmap_viz_.queryHDMap(veh_pose_enu, comp_cfg_.hdmap_search_range(), map_viz_enu_trans_,
    //                       comp_cfg_.viz_debias());
    // fg_msg::SceneUpdate hdmap_viz_msg;
    // hdmap_viz_.setHDMapViz(hdmap_viz_.hd_lanes_, cur_t_usec, pub_id_, &hdmap_viz_msg,
    //                        map_viz_enu_trans_, utm_zone_, comp_cfg_.viz_debias());
    // foxglove_server_->SendMessage("/map_service/hdmap_viz", cur_t_usec, hdmap_viz_msg);

    // if (kPubImg_) {
    //   if (!pubImage(cur_t_usec)) {
    //     VWARN("failed to pub image");
    //   }
    // }

    return true;
}

// void SLTPlanTestComponent::perceptionRoadCallback(const std::shared_ptr<PercMsg>& perc_msg) {
//   const double timestamp = perc_msg->header().measurement_time();
//   const Time t_usec = fromSeconds(timestamp);

//   fg_msg::SceneUpdate permap_scene;
//   fg::sceneEntityPerceptionMapConvertor(timestamp, *perc_msg, "veh_pose_cur-zero-z",
//   permap_scene);

//   foxglove_server_->SendMessage("/scene/perception_bev_maps", t_usec, permap_scene);
//   // send ego position
//   fg_msg::SceneUpdate ego_scene;
//   fg::sceneEntityEgoConvertor(timestamp, "veh_pose_cur-zero-z", comp_cfg_.vis_radius(),
//   ego_scene); foxglove_server_->SendMessage("/map_service/ego", t_usec, ego_scene);

//   // send Transform
//   Transformation3 vehicle_pose_enu;
//   if (!pose_service_->poseEvaluator(timestamp, vehicle_pose_enu)) {
//     VERROR("SLTPlanTestComponent::poseService failed to get vehicle pose");
//     return;
//   }
//   if (!gps_start_set_.load()) {
//     gps_start_pose_ = vehicle_pose_enu;
//     gps_start_set_.store(true);
//   }
//   foxglove_server_->SendTransform("veh_pose_start", t_usec, gps_start_pose_, "enu", "seq_start");
//   foxglove_server_->SendTransform("veh_pose_cur", t_usec, vehicle_pose_enu, "enu",
//   "veh_pose_cur");

//   kinematics::Transformation3 zero_z_pose = vehicle_pose_enu;
//   zero_z_pose.setTranslation(
//       Vector3d(zero_z_pose.getTranslation().x(), zero_z_pose.getTranslation().y(), 0.0));
//   foxglove_server_->SendTransform("veh_pose_zero_z", t_usec, zero_z_pose, "enu",
//                                   "veh_pose_cur-zero-z");

//   if (kPubImg_) {
//     if (!pubImage(t_usec)) {
//       VWARN("failed to pub image");
//     }
//   }

//   slt_plan::sensor::Camera front120_calib;
//   if (!ptr_calib_manager_->GetCameraParam("ADAS_Front120", &front120_calib)) {
//     VERROR("Failed to get lidar param from calibration manager");
//   } else {
//     auto trans_vehicle_cam = front120_calib.GetExtrinc();
//     foxglove_server_->SendTransform("cam_pose_cur", t_usec, trans_vehicle_cam,
//                                     "veh_pose_cur-zero-z", "cam_pose_cur");
//   }

//   fg_msg::LocationFix location_fix;
//   Eigen::Vector3d LatLonH = map_viz_enu_trans_.Global2LLH(vehicle_pose_enu.getTranslation());
//   double cur_lat, cur_lon;
//   projection::Geodict::GCJ02toWGS84(LatLonH[1], LatLonH[0], cur_lon, cur_lat);
//   fillLocalization(location_fix, cur_lon, cur_lat, t_usec);

//   foxglove_server_->SendMessage("/location", t_usec, location_fix);
// }

// void SLTPlanTestComponent::perceptionObstaclesCallback(const std::shared_ptr<ObsMsg>& obs_msg) {
//   const double timestamp = obs_msg->header().measurement_time();
//   const Time t_usec = fromSeconds(timestamp);

//   fg_msg::SceneUpdate obs_scene;
//   fg::sceneEntityObstacleConvertor(timestamp, *obs_msg, "veh_pose_cur-zero-z", obs_scene);

//   foxglove_server_->SendMessage("/scene/perception_obstacles", t_usec, obs_scene);
// }

// void SLTPlanTestComponent::worldModelCallback(const std::shared_ptr<WorldModel>& wm_msg) {
//   const double timestamp = wm_msg->header().measurement_time();
//   const Time t_usec = fromSeconds(timestamp);

//   fg_msg::SceneUpdate wm_scene;
//   fg::sceneEntityWorldModelConvertor(timestamp, *wm_msg, 0, 0, 0, false, "enu",
//   map_viz_enu_trans_,
//                                      wm_scene, comp_cfg_.viz_debias());
//   foxglove_server_->SendMessage("/scene/world_model", t_usec, wm_scene);
// }

// void SLTPlanTestComponent::sdmapCallback(const std::shared_ptr<SDMapMsg>& sdmap_msg) {
//   if (!gps_start_set_.load()) {
//     return;
//   }
//   const double cur_t_sec = sdmap_msg->header().measurement_time();
//   const Time cur_t_usec = fromSeconds(cur_t_sec);

//   fg_msg::SceneUpdate sdmap_out_msg;
// #if HDAIR_VERSION == 2
//   fillSDMapLinkViz(cur_t_usec, sdmap_msg, &sdmap_out_msg);
// #endif
//   foxglove_server_->SendMessage("/map_service/sdmap_viz", cur_t_usec, sdmap_out_msg);
// }

// void SLTPlanTestComponent::manualMapCallback(const std::shared_ptr<ManualMap>& manual_map_msg) {
//   const double t_sec = manual_map_msg->header().measurement_time();
//   const Time t_usec = fromSeconds(t_sec);

//   fg_msg::SceneUpdate manual_map_scene;
// #if HDAIR_VERSION == 1
//   fillManualMapLinkViz(t_usec, manual_map_msg, &manual_map_scene);
// #endif
//   foxglove_server_->SendMessage("/map_service/manual_map_viz", t_usec, manual_map_scene);
// }

// bool SLTPlanTestComponent::pubImage(const Time& t_usec) {
//   std::string img_path;
//   if (findClosestTimestamp(image_t_nm_, t_usec, img_path)) {
//     fg_msg::CompressedImage img_msg;
//     fg::utility::SetMsgTimeStamp(t_usec, &img_msg);
//     img_msg.set_frame_id("cam_pose_cur");
//     cv::Mat img = cv::imread(img_path);
//     if (img.empty()) {
//       VERROR("failed to load image " << img_path);
//       return false;
//     } else {
//       fg::utility::SetImgMsg(img, ".webp", &img_msg);
//       foxglove_server_->SendMessage("image", t_usec, img_msg);
//       VDEBUG("send image success");
//     }
//   } else {
//     VERROR("failed to find image");
//     return false;
//   }
//   VDEBUG("pub image success");
//   slt_plan::sensor::Camera front120_calib;
//   if (!ptr_calib_manager_->GetCameraParam("ADAS_Front120", &front120_calib)) {
//     VERROR("Failed to get lidar param from calibration manager");
//   } else {
//     fg_msg::CameraCalibration cam_msg;
//     fillCameraCalib(front120_calib, t_usec, "cam_pose_cur", cam_msg);
//     foxglove_server_->SendMessage("cam_front120_calib", t_usec, cam_msg);
//   }
//   return true;
// }

}  // namespace slt_plan