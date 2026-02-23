/*
 * Copyright (c) 2023 by rhino.auto. , All Rights Reserved.
 * @Author: ziyang.meng ziyang.meng@rhino.auto
 * @Date: 2023-08-24 14:09:12
 *
 */

// #include "slam_common/coordinate/projection.h"
#include "include/foxglove/convertor.h"
#include "include/scenario.h"
#include "include/sltplan_viz_interface.h"
#include "include/types.h"

#include <bitset>

namespace fg = slt_plan::foxglove;
namespace fg_msg = ::foxglove;

namespace slt_plan {
using kinematics::Vector3d;
SLTPlanVizInterface::SLTPlanVizInterface() {}

void SLTPlanVizInterface::fillVehPredictionRegion(const double timestamp, Vehicle veh,
                                                  fg_msg::SceneUpdate* veh_pred_msg, double width,
                                                  double length) {
    fg_msg::SceneEntity* veh_pred_entities = veh_pred_msg->add_entities();
    fg::sceneEntityHeaderConvertor(timestamp, pub_id_, "obs_pred_entities", *veh_pred_entities);
    std::array<float, 4> link_color_array = {0.69, 0.88, 0.90, 0.9};
    // veh 1
    for (size_t i = 0; i < veh.PredTraj().size(); ++i) {
        Vector3d pt_enu;
        for (size_t j = 0; j < 2; ++j) pt_enu[j] = veh.PredTraj()[i][j];
        pt_enu[2] = i * 1;
        auto cube = veh_pred_entities->add_cubes();
        std::string shape_pt_name;
        auto id_label = veh_pred_entities->add_texts();

        if (i > 0 && i < veh.PredTraj().size() - 1) {
            fg::cubeConvertor(pt_enu, {0.7, 0.9, 0.9, 0.9}, length, width, *cube);
            shape_pt_name = "Shape" + std::to_string(i);
        } else if (i == 0) {
            // to prevent two end_points from overlapping
            pt_enu[2] -= 0.5;
            fg::cubeConvertor(pt_enu, {0.7, 0.9, 0.9, 0.9}, length, width, *cube);
            shape_pt_name = "Shape_Start";
        } else {
            pt_enu[2] += 0.5;
            fg::cubeConvertor(pt_enu, {0.7, 0.2, 0.2, 0.9}, length, width, *cube);
            shape_pt_name = "Shape_End";
        }
        fg::txtConvertor(pt_enu, link_color_array, 0.1, shape_pt_name, true, *id_label);
    }
}

void SLTPlanVizInterface::fillEgoPlanningRegion(const double timestamp, Vehicle ego_veh,
                                                fg_msg::SceneUpdate* ego_plan_msg, double width,
                                                double length) {
    if (ego_veh.PlanTraj().empty()) return;
    fg_msg::SceneEntity* ego_plan_entities = ego_plan_msg->add_entities();
    fg::sceneEntityHeaderConvertor(timestamp, pub_id_, "ego_plan_entities", *ego_plan_entities);
    std::array<float, 4> link_color_array = {0.69, 0.88, 0.90, 0.9};
    // AINFO << "Plot size is : " << ego_veh.PlanTraj().size();
    for (size_t i = 0; i < ego_veh.PlanTraj().size(); ++i) {
        Vector3d pt_enu;
        for (size_t j = 0; j < 2; ++j) pt_enu[j] = ego_veh.PlanTraj()[i][j];
        pt_enu[2] = i * 1;
        // Vector3d pt_enu = Scenario::Instance()->ego_veh.plan_traj_.pred_traj_[i];
        auto cube = ego_plan_entities->add_cubes();
        std::string shape_pt_name;
        auto id_label = ego_plan_entities->add_texts();

        if (i > 0 && i < ego_veh.PlanTraj().size() - 1) {
            fg::cubeConvertor(pt_enu, {0.2, 0.7, 0.2, 0.9}, length, width, *cube,
                              &ego_veh.PlanTraj()[i][3]);
            shape_pt_name = "Shape" + std::to_string(i);
        } else if (i == 0) {
            // to prevent two end_points from overlapping
            pt_enu[2] -= 0.5;
            fg::cubeConvertor(pt_enu, {0.2, 0.7, 0.2, 0.9}, length, width, *cube);
            shape_pt_name = "Shape_Start";
        } else {
            pt_enu[2] += 0.5;
            fg::cubeConvertor(pt_enu, {0.7, 0.2, 0.2, 0.9}, length, width, *cube);
            shape_pt_name = "Shape_End";
        }
        fg::txtConvertor(pt_enu, link_color_array, 0.1, shape_pt_name, true, *id_label);
    }
}

void SLTPlanVizInterface::fillEgoPaths(const double timestamp, slt_plan::PoseTraj ego_path,
                                       ::foxglove::SceneUpdate* ego_path_msg, size_t iteration_num) {
    if (ego_path.empty()) return;
    fg_msg::SceneEntity* ego_path_entities = ego_path_msg->add_entities();
    fg::sceneEntityHeaderConvertor(timestamp, pub_id_, "obs_plan_entities" + std::to_string(iteration_num), *ego_path_entities);
    std::array<float, 4> link_color_array = {0.69, 0.88, 0.90, 0.9};
    for (size_t i = 0; i < ego_path.size(); ++i) {
        Vector3d pt_enu;
        for (size_t j = 0; j < 2; ++j) pt_enu[j] = ego_path[i][j];
        pt_enu[2] = i * 1;
        // Vector3d pt_enu = Scenario::Instance()->ego_veh.plan_traj_.pred_traj_[i];
        auto cube = ego_path_entities->add_cubes();
        std::string shape_pt_name;
        auto id_label = ego_path_entities->add_texts();

        if (i > 0 && i < ego_path.size() - 1) {
            fg::cubeConvertor(pt_enu, {0.2, 0.7, 0.2, 0.9}, 4.0, 2.5, *cube, &ego_path[i][3]);
            shape_pt_name = "Shape" + std::to_string(i);
        } else if (i == 0) {
            // to prevent two end_points from overlapping
            pt_enu[2] -= 0.5;
            fg::cubeConvertor(pt_enu, {0.2, 0.7, 0.2, 0.9}, 4.0, 2.5, *cube);
            shape_pt_name = "Shape_Start";
        } else {
            pt_enu[2] += 0.5;
            fg::cubeConvertor(pt_enu, {0.7, 0.2, 0.2, 0.9}, 4.0, 2.5, *cube);
            shape_pt_name = "Shape_End";
        }
        fg::txtConvertor(pt_enu, link_color_array, 0.1, shape_pt_name, true, *id_label);
    }
}

}  // namespace slt_plan