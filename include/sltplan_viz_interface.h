/*
 * Copyright (c) 2023 by rhino.auto. , All Rights Reserved.
 * @Author: ziyang.meng ziyang.meng@rhino.auto
 * @Date: 2024-03-211 13:49:17
 *
 */

#pragma once

#include "include/foxglove/foxglove_server.h"
#include "include/scenario.h"
#include "rina_messages/msgs/foxglove/Color.pb.h"
#include "rina_messages/msgs/foxglove/PosesInFrame.pb.h"
#include "rina_messages/msgs/foxglove/SceneUpdate.pb.h"

#include <memory>
#include <string>
// #include "slam_common/gnss_util/enu_transformer.h"
// #include "slam_common/sensor/Camera.h"

// #include "map_service/hdmap/hdmap_helper.h"

#include "localization/proto/hdair.pb.h"
#include "localization/proto/manual_map.pb.h"
#include "localization/proto/new_sdmap.pb.h"
#include "rina_messages/msgs/foxglove/CameraCalibration.pb.h"
#include "rina_messages/msgs/foxglove/LocationFix.pb.h"
#include "rina_messages/msgs/map/sd_map/sdpro.pb.h"

// #if HDAIR_VERSION == 1
// #include "map_service/hdair_v1/geometry.h"
// #include "map_service/hdair_v1/types.h"
// using HDAirMsg = rina::sdmap::SDpro;
// #elif HDAIR_VERSION == 2
// #include "map_service/hdair_v2/geometry.h"
// #include "map_service/hdair_v2/types.h"
// using HDAirMsg = rina::sdmap::HDAir;
// #else
// #error "HDAIR_VERSION must be 1 or 2"
// #endif
// using SDMapMsg = rina::sdmap::NewSDMap;

namespace slt_plan {
class SLTPlanVizInterface {
  public:
    using ManualMap = rina::localization::ManualMapProto;

    SLTPlanVizInterface();

    virtual ~SLTPlanVizInterface() {};
    std::string pub_id_ = "enu";

  protected:
    // void fillObsPredictionRegion(const double timestamp, Scenario scenario_,
    // ::foxglove::SceneUpdate* obs_pred_msg);
    void fillVehPredictionRegion(const double timestamp, Vehicle veh,
                                 ::foxglove::SceneUpdate* veh_pred_msg, double width,
                                 double length);
    void fillEgoPlanningRegion(const double timestamp, Vehicle ego_veh,
                               ::foxglove::SceneUpdate* ego_plan_msg, double width, double length);
    void fillEgoPaths(const double timestamp, slt_plan::PoseTraj ego_path,
                      ::foxglove::SceneUpdate* ego_paths_msg, size_t iteration_num);
};

}  // namespace slt_plan