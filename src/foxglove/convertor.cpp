
#include "include/foxglove/convertor.h"
#include "include/logging.h"

#include <cmath>
#include <iomanip>

namespace slt_plan {

namespace foxglove {

void sceneEntityHeaderConvertor(const double timestamp, const std::string &frame_id,
                                const std::string &id, ::foxglove::SceneEntity &entity) {
    const Time cur_t_usec = fromSeconds(timestamp);
    slt_plan::foxglove::utility::SetMsgTimeStamp(cur_t_usec, &entity);
    entity.set_frame_id(frame_id);
    entity.set_id(id);
}

void sceneEntityEgoConvertor(const double timestamp, const std::string &frame_id,
                             const google::protobuf::RepeatedField<double> vis_radius,
                             ::foxglove::SceneUpdate &scene) {
    ::foxglove::SceneEntity *entity = scene.add_entities();
    sceneEntityHeaderConvertor(timestamp, frame_id, "ego", *entity);

    ::foxglove::Color color;
    color.set_b(0.0);
    color.set_g(1.0);
    color.set_r(0.0);
    color.set_a(1.0);

    ::foxglove::Pose pose;
    pose.mutable_position()->set_x(1.48552f);
    pose.mutable_position()->set_z(0.75045f);

    // arrow
    ::foxglove::ArrowPrimitive *arrow = entity->add_arrows();
    arrow->mutable_color()->set_b(0.0);
    arrow->mutable_color()->set_g(0.0);
    arrow->mutable_color()->set_r(1.0);
    arrow->mutable_color()->set_a(1.0);
    arrow->set_shaft_length(2.0);
    arrow->set_shaft_diameter(0.2);
    arrow->set_head_length(0.4);
    arrow->set_head_diameter(0.3);
    arrow->mutable_pose()->mutable_position()->set_z(1.509);
    // cube
    ::foxglove::CubePrimitive *cube = entity->add_cubes();

    cube->mutable_color()->CopyFrom(color);
    cube->mutable_size()->set_x(5.101);
    cube->mutable_size()->set_y(1.987);
    cube->mutable_size()->set_z(1.509);
    cube->mutable_pose()->mutable_position()->set_x(1.48552f);
    cube->mutable_pose()->mutable_position()->set_z(0.75045f);
    // circle
    {
        for (auto radius : vis_radius) {
            ::foxglove::LinePrimitive *circle = entity->add_lines();
            circleLineConvertor(0, 0, radius, 3, 0, *circle);
        }
    }
    // txt
    ::foxglove::TextPrimitive *txt = entity->add_texts();
    txt->mutable_color()->set_b(1.0);
    txt->mutable_color()->set_g(1.0);
    txt->mutable_color()->set_r(1.0);
    txt->mutable_color()->set_a(1.0);
    txt->mutable_pose()->mutable_position()->set_z(3.f);
    txt->set_billboard(true);
    txt->set_font_size(0.6);
    txt->set_scale_invariant(false);
    std::stringstream ss;
    ss << std::fixed << std::setprecision(3) << "timestamp = " << fromSeconds(timestamp);
    txt->set_text(ss.str());
}

void sceneEntityPerceptionMapConvertor(const double timestamp,
                                       const rina::perception::PerceptionRoad &road,
                                       const std::string &frame_id,
                                       ::foxglove::SceneUpdate &scene) {
    // stoplines
    ::foxglove::SceneEntity *stoplines = scene.add_entities();
    sceneEntityHeaderConvertor(timestamp, frame_id, "permap_stoplines", *stoplines);
    for (auto stop_line : road.stop_line()) {
        ::foxglove::LinePrimitive *line = stoplines->add_lines();
        lineConvertor(stop_line.point(), false, false, {0, 1, 0, 1}, 0.1, *line);
    }
    // roadedges
    ::foxglove::SceneEntity *roadedges = scene.add_entities();
    sceneEntityHeaderConvertor(timestamp, frame_id, "permap_roadedges", *roadedges);
    for (auto road_edge : road.road_edge()) {
        ::foxglove::LinePrimitive *line = roadedges->add_lines();
        lineConvertor(road_edge.point(), false, false, {1, 0, 0, 1}, 0.2, *line);
    }
    // lanelines
    ::foxglove::SceneEntity *lanelines = scene.add_entities();
    sceneEntityHeaderConvertor(timestamp, frame_id, "permap_lanelines", *lanelines);
    for (auto lane_line : road.lane_line()) {
        if (lane_line.line_piecewice().size() >= 1) {
            auto line_type = lane_line.line_piecewice().at(0).type();
            switch (line_type) {
                // single solid
                case rina::perception::LineProperty::LPType::LineProperty_LPType_TYPE_SOLID: {
                    ::foxglove::LinePrimitive *line = lanelines->add_lines();
                    lineConvertor(lane_line.point(), false, false, {0, 0, 1, 1}, 0.1, *line);
                    break;
                }
                // single dashed
                case rina::perception::LineProperty::LPType::LineProperty_LPType_TYPE_DASH:
                case rina::perception::LineProperty::LPType::LineProperty_LPType_TYPE_RAMP_DASH: {
                    ::foxglove::LinePrimitive *line = lanelines->add_lines();
                    lineConvertor(lane_line.point(), true, false, {0, 0, 1, 1}, 0.1, *line);
                    break;
                }
                // double solid
                case rina::perception::LineProperty::LPType::LineProperty_LPType_TYPE_DOUBLE: {
                    google::protobuf::RepeatedPtrField<rina::perception::LinePoint>
                        paralle_left_line;
                    calculateParalle(lane_line.point(), paralle_left_line, 0.08);
                    ::foxglove::LinePrimitive *line = lanelines->add_lines();
                    lineConvertor(paralle_left_line, false, false, {0, 0, 1, 1}, 0.15, *line);

                    google::protobuf::RepeatedPtrField<rina::perception::LinePoint>
                        paralle_right_line;
                    calculateParalle(lane_line.point(), paralle_right_line, -0.08);
                    ::foxglove::LinePrimitive *line2 = lanelines->add_lines();
                    lineConvertor(paralle_right_line, false, false, {0, 0, 1, 1}, 0.15, *line2);
                    break;
                }
                // left solid, right dashed
                case rina::perception::LineProperty::LPType::LineProperty_LPType_TYPE_SOLID_DASH: {
                    google::protobuf::RepeatedPtrField<rina::perception::LinePoint>
                        paralle_left_line;
                    calculateParalle(lane_line.point(), paralle_left_line, 0.08);
                    ::foxglove::LinePrimitive *line = lanelines->add_lines();
                    lineConvertor(paralle_left_line, false, false, {0, 0, 1, 1}, 0.15, *line);

                    google::protobuf::RepeatedPtrField<rina::perception::LinePoint>
                        paralle_right_line;
                    calculateParalle(lane_line.point(), paralle_right_line, -0.08);
                    ::foxglove::LinePrimitive *line2 = lanelines->add_lines();
                    lineConvertor(paralle_right_line, true, false, {0, 0, 1, 1}, 0.15, *line2);
                    break;
                }
                // left dashed, right solid
                case rina::perception::LineProperty::LPType::LineProperty_LPType_TYPE_DASH_SOLID: {
                    google::protobuf::RepeatedPtrField<rina::perception::LinePoint>
                        paralle_left_line;
                    calculateParalle(lane_line.point(), paralle_left_line, 0.08);
                    ::foxglove::LinePrimitive *line = lanelines->add_lines();
                    lineConvertor(paralle_left_line, true, false, {0, 0, 1, 1}, 0.15, *line);

                    google::protobuf::RepeatedPtrField<rina::perception::LinePoint>
                        paralle_right_line;
                    calculateParalle(lane_line.point(), paralle_right_line, -0.08);
                    ::foxglove::LinePrimitive *line2 = lanelines->add_lines();
                    lineConvertor(paralle_right_line, false, false, {0, 0, 1, 1}, 0.15, *line2);
                    break;
                }
                default:
                    ::foxglove::LinePrimitive *line = lanelines->add_lines();
                    lineConvertor(lane_line.point(), false, false, {0, 0, 1, 1}, 0.1, *line);
                    break;
            }
            if (lane_line.line_piecewice().at(0).waitlane()) {  // overlay for waiting lane
                ::foxglove::LinePrimitive *line = lanelines->add_lines();
                lineConvertor(lane_line.point(), false, false, {0, 1, 1, 0.2}, 0.3, *line);
            }
            if (lane_line.line_piecewice().at(0).split())  // split is actually diversion
            {                                              // overlay for diversion
                ::foxglove::LinePrimitive *line = lanelines->add_lines();
                lineConvertor(lane_line.point(), false, false, {1, 0, 0, 0.2}, 0.4, *line);
            }
        }
    }
    // lanecenterlines
    ::foxglove::SceneEntity *centerlines = scene.add_entities();
    sceneEntityHeaderConvertor(timestamp, frame_id, "permap_centerlines", *centerlines);
    for (const auto &center_line : road.center_line()) {
        ::foxglove::LinePrimitive *line = centerlines->add_lines();
        lineConvertor(center_line.point(), false, false, {0.5, 0.5, 0.5, 0.2}, 0.08, *line);
        ::foxglove::ArrowPrimitive *arrow = centerlines->add_arrows();
        arrow->mutable_color()->set_b(0.0);
        arrow->mutable_color()->set_g(1.0);
        arrow->mutable_color()->set_r(0.0);
        arrow->mutable_color()->set_a(0.5);
        arrow->set_head_diameter(0.4);
        arrow->set_head_length(0.4);
        arrow->set_shaft_diameter(0.2);
        arrow->set_shaft_length(0.7);
        arrow->mutable_pose()->mutable_position()->set_x(
            center_line.point().at(center_line.point_size() - 2).point().x());
        arrow->mutable_pose()->mutable_position()->set_y(
            center_line.point().at(center_line.point_size() - 2).point().y());
        arrow->mutable_pose()->mutable_position()->set_z(
            center_line.point().at(center_line.point_size() - 2).point().z());
        Eigen::Quaterniond q =
            calculateQuaternionFromPoints(center_line.point().at(center_line.point_size() - 2),
                                          center_line.point().at(center_line.point_size() - 1));
        arrow->mutable_pose()->mutable_orientation()->set_x(q.x());
        arrow->mutable_pose()->mutable_orientation()->set_y(q.y());
        arrow->mutable_pose()->mutable_orientation()->set_z(q.z());
        arrow->mutable_pose()->mutable_orientation()->set_w(q.w());
    }
}

void sceneEntityObstacleConvertor(const double &timestamp,
                                  const rina::perception::PerceptionObstacles &obs,
                                  const std::string &frame_id, ::foxglove::SceneUpdate &scene) {
    ::foxglove::SceneEntity *entity = scene.add_entities();
    sceneEntityHeaderConvertor(timestamp, frame_id, "obstacles", *entity);

    for (auto obstacle : obs.perception_obstacles()) {
        Eigen::AngleAxisd a = Eigen::AngleAxisd(obstacle.theta(), Eigen::Vector3d::UnitZ());
        Eigen::Quaterniond q(a);
        ::foxglove::Pose pose_used;
        pose_used.mutable_position()->set_x(obstacle.position().x());
        pose_used.mutable_position()->set_y(obstacle.position().y());
        pose_used.mutable_position()->set_z(obstacle.position().z());
        pose_used.mutable_orientation()->set_x(q.x());
        pose_used.mutable_orientation()->set_y(q.y());
        pose_used.mutable_orientation()->set_z(q.z());
        pose_used.mutable_orientation()->set_w(q.w());

        ::foxglove::CubePrimitive *cube = entity->add_cubes();
        cube->mutable_color()->set_b(0.84765625);
        cube->mutable_color()->set_g(0.796875);
        cube->mutable_color()->set_r(0.7265625);
        cube->mutable_color()->set_a(1.0);
        cube->mutable_pose()->CopyFrom(pose_used);
        cube->mutable_size()->set_x(obstacle.length());
        cube->mutable_size()->set_y(obstacle.width());
        cube->mutable_size()->set_z(obstacle.height());

        ::foxglove::TextPrimitive *txt = entity->add_texts();
        txt->mutable_color()->set_b(1.0);
        txt->mutable_color()->set_g(1.0);
        txt->mutable_color()->set_r(1.0);
        txt->mutable_color()->set_a(1.0);
        txt->mutable_pose()->CopyFrom(pose_used);
        txt->mutable_pose()->mutable_position()->set_z(obstacle.position().z() + obstacle.height() +
                                                       1.0f);
        txt->set_billboard(true);
        txt->set_font_size(0.5);
        txt->set_scale_invariant(false);
        std::stringstream ss;
        ss << obstacle.id() << ",";
        ss << rina::perception::ObstacleType_Name(obstacle.type()) << "\n";
        txt->set_text(ss.str());
    }
}

// void sceneEntityWorldModelConvertor(
//     const double timestamp, const rina::wm::WorldModel world_model,
//     const double offset_x, const double offset_y, const double altitude,
//     bool enable_decorated, const std::string &frame_id,
//     const gnss_utils::ENUTransformer &enu_trans, ::foxglove::SceneUpdate &scene,
//     bool debiasing, int show_index, bool presuc, bool neighbor_forward)
// {
//   if (world_model.is_empty())
//   {
//     return;
//   }
//   // if need debiasing
//   auto convertPoint = [&enu_trans](const rina::common::PointENU &point)
//   {
//     Vector3d pt_gcj = enu_trans.Global2LLH(Vector3d(point.x(), point.y(), point.z()));
//     double lat, lon;
//     projection::Geodict::GCJ02toWGS84(pt_gcj[1], pt_gcj[0], lon, lat);
//     Vector3d pt = enu_trans.LLH2Global(Vector3d(lat, lon, point.z()));
//     rina::common::PointENU pt_enu;
//     pt_enu.set_x(pt[0]);
//     pt_enu.set_y(pt[1]);
//     pt_enu.set_z(pt[2]);
//     return pt_enu;
//   };
//   auto convertPoints = [&enu_trans](const rina::common::Curve &curve)
//   {
//     rina::common::Curve pts_enu;
//     if (curve.point_size())
//     {
//       for (const auto &point : curve.point())
//       {
//         Vector3d pt_gcj = enu_trans.Global2LLH(Vector3d(point.x(), point.y(), point.z()));
//         double lat, lon;
//         projection::Geodict::GCJ02toWGS84(pt_gcj[1], pt_gcj[0], lon, lat);
//         Vector3d pt = enu_trans.LLH2Global(Vector3d(lat, lon, point.z()));
//         auto *add_p_enu = pts_enu.add_point();
//         add_p_enu->set_x(pt[0]);
//         add_p_enu->set_y(pt[1]);
//         add_p_enu->set_z(pt[2]);
//       }
//       return pts_enu;
//     }
//     else
//     {
//       return curve;
//     }
//   };
//   if (show_index == 0)
//   {
//     // lanelines
//     ::foxglove::SceneEntity *laneline_markers = scene.add_entities();
//     sceneEntityHeaderConvertor(timestamp, frame_id, "roadmap_lanelines", *laneline_markers);
//     VINFO("world_model.wmlaneline size: " << world_model.wmlaneline_size());
//     for (const auto &wmll : world_model.wmlaneline())
//     {
//       ::foxglove::LinePrimitive *line = laneline_markers->add_lines();
//       if (debiasing)
//       {
//         lineConvertor(convertPoints(wmll.polyline()), offset_x, offset_y, altitude, false,
//                       enable_decorated, {0.976, 0.804, 0.527, 1.0}, 0.1, *line);
//       }
//       else
//       {
//         lineConvertor(wmll.polyline(), offset_x, offset_y, altitude, false,
//                       enable_decorated, {0.976, 0.804, 0.527, 1.0}, 0.1, *line);
//       }
//       VINFO("wmll.polyline size: " << wmll.polyline().point_size());
//       VINFO("wmll.polyline utm_e: " << wmll.polyline().point(0).x());
//       VINFO("wmll.polyline utm_n: " << wmll.polyline().point(0).y());
//     }
//     // roadedges
//     ::foxglove::SceneEntity *roadedge_markers = scene.add_entities();
//     sceneEntityHeaderConvertor(timestamp, frame_id, "roadmap_roadedges", *roadedge_markers);
//     VINFO("world_model.wmroadedge size: " << world_model.wmroadedge_size());
//     for (const auto &wmre : world_model.wmroadedge())
//     {
//       ::foxglove::LinePrimitive *line = roadedge_markers->add_lines();
//       if (debiasing)
//       {
//         lineConvertor(convertPoints(wmre.polyline()), offset_x, offset_y, altitude, false,
//                       enable_decorated, {0.976, 0.804, 0.527, 1.0}, 0.2, *line);
//       }
//       else
//       {
//         lineConvertor(wmre.polyline(), offset_x, offset_y, altitude, false,
//                       enable_decorated, {0.976, 0.804, 0.527, 1.0}, 0.2, *line);
//       }
//     }
//     // stoplines
//     ::foxglove::SceneEntity *stopline_markers = scene.add_entities();
//     sceneEntityHeaderConvertor(timestamp, frame_id, "roadmap_stoplines", *stopline_markers);
//     VINFO("world_model.wmstopline size: " << world_model.wmstopline_size());
//     for (const auto &wmsl : world_model.wmstopline())
//     {
//       ::foxglove::LinePrimitive *line = stopline_markers->add_lines();
//       if (debiasing)
//       {
//         lineConvertor(convertPoints(wmsl.polyline()), offset_x, offset_y, altitude, false,
//                       enable_decorated, {0.0, 0.0, 1.0, 1.0}, 0.1, *line);
//       }
//       else
//       {
//         lineConvertor(wmsl.polyline(), offset_x, offset_y, altitude, false,
//                       enable_decorated, {0.0, 0.0, 1.0, 1.0}, 0.1, *line);
//       }
//     }
//   }
//   else if (show_index == 1)
//   {
//     // wmroad
//     ::foxglove::SceneEntity *wmroad_markers = scene.add_entities();
//     sceneEntityHeaderConvertor(timestamp, frame_id, "wmroad", *wmroad_markers);
//     VINFO("world_model.wmroad size: " << world_model.wmroad_size());
//     for (const auto &wmroad : world_model.wmroad())
//     {
//       // road ref polyline
//       if (wmroad.has_polyline())
//       {
//         const auto &polyline = wmroad.polyline();
//         ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//         if (debiasing)
//         {
//           lineConvertor(convertPoints(wmroad.polyline()), offset_x, offset_y, altitude, true,
//                         enable_decorated, {0.0, 0.0, 0.8, 0.5}, 0.1, *line);
//         }
//         else
//         {
//           lineConvertor(wmroad.polyline(), offset_x, offset_y, altitude, true,
//                         enable_decorated, {0.0, 0.0, 0.8, 0.5}, 0.1, *line);
//         }
//       }
//       // wmlane
//       VINFO("wmroad.wmlane size: " << wmroad.wmlane_size());
//       for (const auto &wmlane : wmroad.wmlane())
//       {
//         //     // lane
//         if (wmlane.has_lane() && !wmlane.is_implicit())
//         {
//           //       // center line
//           if (!enable_decorated)
//           {
//             if (wmlane.lane().has_central_curve())
//             {
//               ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//               if (debiasing)
//               {
//                 lineConvertor(convertPoints(wmlane.lane().central_curve()), offset_x, offset_y,
//                               altitude, true, false, {0.5, 0.5, 0.5, 0.4}, 0.1, *line);
//               }
//               else
//               {
//                 lineConvertor(wmlane.lane().central_curve(), offset_x, offset_y,
//                               altitude, true, false, {0.5, 0.5, 0.5, 0.4}, 0.1, *line);
//               }
//               // presuc and left/right neighbor_forward txt
//               ::foxglove::TextPrimitive *txt = wmroad_markers->add_texts();
//               std::string content;
//               if (presuc)
//               {
//                 content = "P ";
//                 if (wmlane.lane().predecessor_id_size() == 0)
//                 {
//                   content += "Na";
//                 }
//                 else
//                 {
//                   for (const auto &id : wmlane.lane().predecessor_id())
//                   {
//                     content += " " + id;
//                   }
//                 }
//                 content += "|" + wmlane.lane().id() + "|";
//                 if (wmlane.lane().successor_id_size() == 0)
//                 {
//                   content += "Na";
//                 }
//                 else
//                 {
//                   for (const auto &id : wmlane.lane().successor_id())
//                   {
//                     content += " " + id;
//                   }
//                 }
//                 content += " S\n";
//               }
//               if (neighbor_forward)
//               {
//                 content += "L ";
//                 if (wmlane.lane().left_neighbor_forward_lane_id_size() == 0)
//                 {
//                   content += "Na";
//                 }
//                 else
//                 {
//                   for (const auto &id : wmlane.lane().left_neighbor_forward_lane_id())
//                   {
//                     content += " " + id;
//                   }
//                 }
//                 content += "|" + wmlane.lane().id() + "|";
//                 if (wmlane.lane().right_neighbor_forward_lane_id_size() == 0)
//                 {
//                   content += "Na";
//                 }
//                 else
//                 {
//                   for (const auto &id : wmlane.lane().right_neighbor_forward_lane_id())
//                   {
//                     content += " " + id;
//                   }
//                 }
//                 content += " R\n";
//               }
//               if (debiasing)
//               {
//                 txtConvertor(convertPoints(wmlane.lane().central_curve()), offset_x, offset_y,
//                              altitude, {0.5, 0.5, 0.5, 0.4}, 0.5, content, 0, *txt);
//               }
//               else
//               {
//                 txtConvertor(wmlane.lane().central_curve(), offset_x, offset_y,
//                              altitude, {0.5, 0.5, 0.5, 0.4}, 0.5, content, 0, *txt);
//               }
//               // lane turn txt
//               ::foxglove::TextPrimitive *laneturn_txt = wmroad_markers->add_texts();
//               std::string turn_txt;
//               if (wmlane.lane().turn_size() == 0)
//               {
//                 // turn_txt += "Na";
//               }
//               else
//               {
//                 for (const auto &turn : wmlane.lane().turn())
//                 {
//                   // NO_TURN = 1;
//                   // LEFT_TURN = 2;
//                   // RIGHT_TURN = 3;
//                   // U_TURN = 4;
//                   // UNKNOWN = 5;
//                   switch (turn)
//                   {
//                   case rina::wm::Lane::NO_TURN:
//                     turn_txt += "S ";
//                     break;
//                   case rina::wm::Lane::LEFT_TURN:
//                     turn_txt += "L ";
//                     break;
//                   case rina::wm::Lane::RIGHT_TURN:
//                     turn_txt += "R ";
//                     break;
//                   case rina::wm::Lane::U_TURN:
//                     turn_txt += "U ";
//                     break;
//                   default:
//                     // turn_txt += "Na ";
//                     break;
//                   }
//                 }
//               }
//               if (debiasing)
//               {
//                 txtConvertor(convertPoints(wmlane.lane().central_curve()), offset_x, offset_y,
//                              altitude, {0.5, 0.5, 0.5, 0.4}, 1, turn_txt, 0, *laneturn_txt);
//               }
//               else
//               {
//                 txtConvertor(wmlane.lane().central_curve(), offset_x, offset_y,
//                              altitude, {0.5, 0.5, 0.5, 0.4}, 1, turn_txt, 0, *laneturn_txt);
//               }
//               // lane direction arrow
//               if (wmlane.lane().central_curve().point_size() > 4)
//               {
//                 // localmap centerline direction
//                 ::foxglove::ArrowPrimitive *arrow = wmroad_markers->add_arrows();
//                 arrow->mutable_color()->set_b(1.0);
//                 arrow->mutable_color()->set_g(0.0);
//                 arrow->mutable_color()->set_r(0.0);
//                 arrow->mutable_color()->set_a(0.5);
//                 arrow->set_head_diameter(0.4);
//                 arrow->set_head_length(0.4);
//                 arrow->set_shaft_diameter(0.2);
//                 arrow->set_shaft_length(1.4);

//                 rina::common::PointENU pt_1, pt_2;
//                 if (debiasing)
//                 {
//                   pt_1 =
//                   convertPoint(wmlane.lane().central_curve().point().at(wmlane.lane().central_curve().point_size()
//                   - 3)); pt_2 =
//                   convertPoint(wmlane.lane().central_curve().point().at(wmlane.lane().central_curve().point_size()
//                   - 1));
//                 }
//                 else
//                 {
//                   pt_1 =
//                   wmlane.lane().central_curve().point().at(wmlane.lane().central_curve().point_size()
//                   - 3); pt_2 =
//                   wmlane.lane().central_curve().point().at(wmlane.lane().central_curve().point_size()
//                   - 1);
//                 }
//                 arrow->mutable_pose()->mutable_position()->set_x(pt_1.x() - offset_x);
//                 arrow->mutable_pose()->mutable_position()->set_y(pt_1.y() - offset_y);
//                 arrow->mutable_pose()->mutable_position()->set_z(altitude);
//                 Eigen::Quaterniond q = calculateQuaternionFromPoints(pt_1, pt_2);
//                 arrow->mutable_pose()->mutable_orientation()->set_x(q.x());
//                 arrow->mutable_pose()->mutable_orientation()->set_y(q.y());
//                 arrow->mutable_pose()->mutable_orientation()->set_z(q.z());
//                 arrow->mutable_pose()->mutable_orientation()->set_w(q.w());
//               }
//             }
//           }
//           // line boundary
//           std::array<float, 4> line_color;
//           double line_thickness;
//           if (wmlane.lane().has_left_boundary() && !wmlane.lane().left_boundary().virtual_())
//           {
//             // left bound line
//             if (wmlane.lane().left_boundary().boundary_type_size() == 0 ||
//                 wmlane.lane().left_boundary().boundary_type().at(0).types().at(0) !=
//                 rina::wm::LaneBoundaryType::DOUBLE_YELLOW)
//             {
//               ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//               getColorAndThickness(wmlane.lane().left_boundary(), line_color, line_thickness);
//               if (debiasing)
//               {
//                 lineConvertor(convertPoints(wmlane.lane().left_boundary().curve()), offset_x,
//                 offset_y, altitude,
//                               getDashed(wmlane.lane().left_boundary()), enable_decorated,
//                               line_color, line_thickness, *line);
//               }
//               else
//               {
//                 lineConvertor(wmlane.lane().left_boundary().curve(), offset_x, offset_y,
//                 altitude,
//                               getDashed(wmlane.lane().left_boundary()), enable_decorated,
//                               line_color, line_thickness, *line);
//               }
//             }
//             else
//             {
//               ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//               rina::common::Curve paralle_left_line;
//               calculateParalle(wmlane.lane().left_boundary().curve(), paralle_left_line, 0.08);
//               getColorAndThickness(wmlane.lane().left_boundary(), line_color, line_thickness);
//               if (debiasing)
//               {
//                 lineConvertor(convertPoints(paralle_left_line), offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().left_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line);
//               }
//               else
//               {
//                 lineConvertor(paralle_left_line, offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().left_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line);
//               }
//               ::foxglove::LinePrimitive *line2 = wmroad_markers->add_lines();
//               rina::common::Curve paralle_right_line;
//               calculateParalle(wmlane.lane().left_boundary().curve(), paralle_right_line, -0.08);
//               getColorAndThickness(wmlane.lane().left_boundary(), line_color, line_thickness);
//               if (debiasing)
//               {
//                 lineConvertor(convertPoints(paralle_right_line), offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().left_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line2);
//               }
//               else
//               {
//                 lineConvertor(paralle_right_line, offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().left_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line2);
//               }
//             }
//             if (!enable_decorated)
//             {
//               ::foxglove::SpherePrimitive *front_boal = wmroad_markers->add_spheres();
//               sphereConvertor(convertPoints(wmlane.lane().left_boundary().curve()), offset_x,
//               offset_y, altitude, true,
//                               {0.0, 0.0, 1.0, 1.0}, 0.5, *front_boal);
//               ::foxglove::SpherePrimitive *back_boal = wmroad_markers->add_spheres();
//               sphereConvertor(convertPoints(wmlane.lane().left_boundary().curve()), offset_x,
//               offset_y, altitude, false,
//                               {0.0, 1.0, 0.0, 1.0}, 0.5, *back_boal);
//             }
//           }
//           if (wmlane.lane().has_right_boundary() && !wmlane.lane().right_boundary().virtual_())
//           {
//             // right bound line
//             if (wmlane.lane().right_boundary().boundary_type_size() == 0 ||
//                 wmlane.lane().right_boundary().boundary_type().at(0).types().at(0) !=
//                 rina::wm::LaneBoundaryType::DOUBLE_YELLOW)
//             {
//               ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//               getColorAndThickness(wmlane.lane().right_boundary(), line_color, line_thickness);
//               if (debiasing)
//               {
//                 lineConvertor(convertPoints(wmlane.lane().right_boundary().curve()), offset_x,
//                 offset_y, altitude,
//                               getDashed(wmlane.lane().right_boundary()), enable_decorated,
//                               line_color, line_thickness, *line);
//               }
//               else
//               {
//                 lineConvertor(wmlane.lane().right_boundary().curve(), offset_x, offset_y,
//                 altitude,
//                               getDashed(wmlane.lane().right_boundary()), enable_decorated,
//                               line_color, line_thickness, *line);
//               }
//             }
//             else
//             {
//               ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//               rina::common::Curve paralle_left_line;
//               calculateParalle(wmlane.lane().right_boundary().curve(), paralle_left_line, 0.08);
//               getColorAndThickness(wmlane.lane().right_boundary(), line_color, line_thickness);
//               if (debiasing)
//               {
//                 lineConvertor(convertPoints(paralle_left_line), offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().right_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line);
//               }
//               else
//               {
//                 lineConvertor(paralle_left_line, offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().right_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line);
//               }
//               ::foxglove::LinePrimitive *line2 = wmroad_markers->add_lines();
//               rina::common::Curve paralle_right_line;
//               calculateParalle(wmlane.lane().right_boundary().curve(), paralle_right_line,
//               -0.08); getColorAndThickness(wmlane.lane().right_boundary(), line_color,
//               line_thickness); if (debiasing)
//               {
//                 lineConvertor(convertPoints(paralle_right_line), offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().right_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line2);
//               }
//               else
//               {
//                 lineConvertor(paralle_right_line, offset_x, offset_y, altitude,
//                 getDashed(wmlane.lane().right_boundary()),
//                               enable_decorated, {0.0, 0.5, 1.0, 1.0}, line_thickness, *line2);
//               }
//             }
//             if (!enable_decorated)
//             {
//               ::foxglove::SpherePrimitive *front_boal = wmroad_markers->add_spheres();
//               ::foxglove::SpherePrimitive *back_boal = wmroad_markers->add_spheres();
//               if (debiasing)
//               {
//                 sphereConvertor(convertPoints(wmlane.lane().right_boundary().curve()), offset_x,
//                 offset_y, altitude, true,
//                                 {0.0, 0.0, 1.0, 1.0}, 0.5, *front_boal);
//                 sphereConvertor(convertPoints(wmlane.lane().right_boundary().curve()), offset_x,
//                 offset_y, altitude, false,
//                                 {0.0, 1.0, 0.0, 1.0}, 0.5, *back_boal);
//               }
//               else
//               {
//                 sphereConvertor(wmlane.lane().right_boundary().curve(), offset_x, offset_y,
//                 altitude, true,
//                                 {0.0, 0.0, 1.0, 1.0}, 0.5, *front_boal);
//                 sphereConvertor(wmlane.lane().right_boundary().curve(), offset_x, offset_y,
//                 altitude, false,
//                                 {0.0, 1.0, 0.0, 1.0}, 0.5, *back_boal);
//               }
//             }
//           }
//         }
//       }
//       // left edge
//       if (wmroad.has_left_edge())
//       {
//         ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//         if (debiasing)
//         {
//           lineConvertor(convertPoints(wmroad.left_edge().polyline()), offset_x, offset_y,
//           altitude, false, enable_decorated,
//                         {0.5, 0.0, 0.0, 0.5}, 0.2, *line);
//         }
//         else
//         {
//           lineConvertor(wmroad.left_edge().polyline(), offset_x, offset_y, altitude, false,
//           enable_decorated,
//                         {0.5, 0.0, 0.0, 0.5}, 0.2, *line);
//         }
//       }
//       // right edge
//       if (wmroad.has_right_edge())
//       {
//         ::foxglove::LinePrimitive *line = wmroad_markers->add_lines();
//         if (debiasing)
//         {
//           lineConvertor(convertPoints(wmroad.right_edge().polyline()), offset_x, offset_y,
//           altitude, false, enable_decorated,
//                         {0.5, 0.0, 0.0, 0.5}, 0.2, *line);
//         }
//         else
//         {
//           lineConvertor(wmroad.right_edge().polyline(), offset_x, offset_y, altitude, false,
//           enable_decorated,
//                         {0.5, 0.0, 0.0, 0.5}, 0.2, *line);
//         }
//       }
//     }
//   }
// }

void circleLineConvertor(double offset_x, double offset_y, double radius, double step_angle,
                         double altitude, ::foxglove::LinePrimitive &line) {
    line.mutable_color()->set_b(1);
    line.mutable_color()->set_g(0);
    line.mutable_color()->set_r(0);
    line.mutable_color()->set_a(0.75);
    line.set_thickness(0.08);
    line.set_scale_invariant(false);
    line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_STRIP);

    int steps = 360 / step_angle;
    for (int i = 0; i < steps; i++) {
        double x = offset_x + radius * std::cos(i * step_angle * M_PI / 180.0);
        double y = offset_y + radius * std::sin(i * step_angle * M_PI / 180.0);
        ::foxglove::Point3 *pt = line.add_points();
        pt->set_x(x);
        pt->set_y(y);
        pt->set_z(altitude);
    }
}

void lineConvertor(const rina::common::Curve &curve, double offset_x, double offset_y,
                   double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4> &color_array, double thickness,
                   ::foxglove::LinePrimitive &line) {
    if (enable_decorated) {
        line.mutable_color()->set_b(1.0);
        line.mutable_color()->set_g(1.0);
        line.mutable_color()->set_r(1.0);
        line.mutable_color()->set_a(1.0);
    } else {
        line.mutable_color()->set_b(color_array.at(0));
        line.mutable_color()->set_g(color_array.at(1));
        line.mutable_color()->set_r(color_array.at(2));
        line.mutable_color()->set_a(color_array.at(3));
    }
    line.set_thickness(thickness);
    line.set_scale_invariant(false);
    if (is_dashed) {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_LIST);
    } else {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_STRIP);
    }
    for (const auto &p : curve.point()) {
        ::foxglove::Point3 *pt = line.add_points();
        pt->set_x(p.x() - offset_x);
        pt->set_y(p.y() - offset_y);
        pt->set_z(altitude);
    }
}

void lineConvertor(const std::vector<rina::common::PointENU> &points, double offset_x,
                   double offset_y, double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4> &color_array, double thickness,
                   ::foxglove::LinePrimitive &line) {
    if (enable_decorated) {
        line.mutable_color()->set_b(1.0);
        line.mutable_color()->set_g(1.0);
        line.mutable_color()->set_r(1.0);
        line.mutable_color()->set_a(1.0);
    } else {
        line.mutable_color()->set_b(color_array.at(0));
        line.mutable_color()->set_g(color_array.at(1));
        line.mutable_color()->set_r(color_array.at(2));
        line.mutable_color()->set_a(color_array.at(3));
    }
    line.set_thickness(thickness);
    line.set_scale_invariant(false);
    if (is_dashed) {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_LIST);
    } else {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_STRIP);
    }
    for (const auto &p : points) {
        ::foxglove::Point3 *pt = line.add_points();
        pt->set_x(p.x() - offset_x);
        pt->set_y(p.y() - offset_y);
        pt->set_z(altitude);
    }
}

void lineConvertor(const std::vector<Vector3d> &points, double offset_x, double offset_y,
                   double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4> &color_array, double thickness,
                   ::foxglove::LinePrimitive &line) {
    if (enable_decorated) {
        line.mutable_color()->set_b(1.0);
        line.mutable_color()->set_g(1.0);
        line.mutable_color()->set_r(1.0);
        line.mutable_color()->set_a(1.0);
    } else {
        line.mutable_color()->set_b(color_array.at(0));
        line.mutable_color()->set_g(color_array.at(1));
        line.mutable_color()->set_r(color_array.at(2));
        line.mutable_color()->set_a(color_array.at(3));
    }
    line.set_thickness(thickness);
    line.set_scale_invariant(false);
    if (is_dashed) {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_LIST);
    } else {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_STRIP);
    }
    for (const auto &p : points) {
        ::foxglove::Point3 *pt = line.add_points();
        pt->set_x(p[0] - offset_x);
        pt->set_y(p[1] - offset_y);
        pt->set_z(altitude);
    }
}

void lineConvertor(const google::protobuf::RepeatedPtrField<rina::perception::LinePoint> &curve,
                   bool is_dashed, bool enable_decorated, const std::array<float, 4> &color_array,
                   double thickness, ::foxglove::LinePrimitive &line) {
    if (enable_decorated) {
        line.mutable_color()->set_b(1.0);
        line.mutable_color()->set_g(1.0);
        line.mutable_color()->set_r(1.0);
        line.mutable_color()->set_a(1.0);
    } else {
        line.mutable_color()->set_b(color_array.at(0));
        line.mutable_color()->set_g(color_array.at(1));
        line.mutable_color()->set_r(color_array.at(2));
        line.mutable_color()->set_a(color_array.at(3));
    }
    line.set_thickness(thickness);
    line.set_scale_invariant(false);
    if (is_dashed) {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_LIST);
    } else {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_STRIP);
    }
    for (const auto &p : curve) {
        ::foxglove::Point3 *pt = line.add_points();
        pt->set_x(p.point().x());
        pt->set_y(p.point().y());
        pt->set_z(p.point().z());
    }
}

void lineConvertor(const std::vector<rina::common::Point3D> &points, double offset_x,
                   double offset_y, double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4> &color_array, double thickness,
                   ::foxglove::LinePrimitive &line) {
    if (enable_decorated) {
        line.mutable_color()->set_b(1.0);
        line.mutable_color()->set_g(1.0);
        line.mutable_color()->set_r(1.0);
        line.mutable_color()->set_a(1.0);
    } else {
        line.mutable_color()->set_b(color_array.at(0));
        line.mutable_color()->set_g(color_array.at(1));
        line.mutable_color()->set_r(color_array.at(2));
        line.mutable_color()->set_a(color_array.at(3));
    }
    line.set_thickness(thickness);
    line.set_scale_invariant(false);
    if (is_dashed) {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_LIST);
    } else {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_STRIP);
    }
    for (const auto &p : points) {
        ::foxglove::Point3 *pt = line.add_points();
        pt->set_x(p.x() - offset_x);
        pt->set_y(p.y() - offset_y);
        pt->set_z(altitude);
    }
}

void lineConvertor(const google::protobuf::RepeatedPtrField<rina::common::Point3D> &curve,
                   bool is_dashed, bool enable_decorated, const std::array<float, 4> &color_array,
                   double thickness, ::foxglove::LinePrimitive &line) {
    if (enable_decorated) {
        line.mutable_color()->set_b(1.0);
        line.mutable_color()->set_g(1.0);
        line.mutable_color()->set_r(1.0);
        line.mutable_color()->set_a(1.0);
    } else {
        line.mutable_color()->set_b(color_array.at(0));
        line.mutable_color()->set_g(color_array.at(1));
        line.mutable_color()->set_r(color_array.at(2));
        line.mutable_color()->set_a(color_array.at(3));
    }
    line.set_thickness(thickness);
    line.set_scale_invariant(false);
    if (is_dashed) {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_LIST);
    } else {
        line.set_type(::foxglove::LinePrimitive_Type::LinePrimitive_Type_LINE_STRIP);
    }
    for (const auto &p : curve) {
        ::foxglove::Point3 *pt = line.add_points();
        pt->set_x(p.x());
        pt->set_y(p.y());
        pt->set_z(p.z());
    }
}

void txtConvertor(const rina::common::Curve &curve, double offset_x, double offset_y,
                  double altitude, const std::array<float, 4> &color_array, double font_size,
                  const std::string &content, bool need_billboard, ::foxglove::TextPrimitive &txt,
                  std::string txt_location) {
    txt.mutable_color()->set_b(color_array.at(0));
    txt.mutable_color()->set_g(color_array.at(1));
    txt.mutable_color()->set_r(color_array.at(2));
    txt.mutable_color()->set_a(color_array.at(3));
    txt.set_font_size(font_size);
    txt.set_scale_invariant(false);
    txt.set_billboard(need_billboard);
    auto point = curve.point().at(curve.point_size() / 2);
    if (txt_location == "start") {
        point = curve.point().at(0);
    } else if (txt_location == "end") {
        point = curve.point().at(curve.point_size() - 1);
    }
    txt.mutable_pose()->mutable_position()->set_x(point.x() - offset_x);
    txt.mutable_pose()->mutable_position()->set_y(point.y() - offset_y);
    txt.mutable_pose()->mutable_position()->set_z(altitude);
    txt.set_text(content);
}

void txtConvertor(const Vector3d &point, const std::array<float, 4> &color_array, double font_size,
                  const std::string &content, bool need_billboard, ::foxglove::TextPrimitive &txt) {
    txt.mutable_pose()->mutable_position()->set_x(point[0]);
    txt.mutable_pose()->mutable_position()->set_y(point[1]);
    txt.mutable_pose()->mutable_position()->set_z(point[2]);

    txt.mutable_color()->set_b(color_array.at(0));
    txt.mutable_color()->set_g(color_array.at(1));
    txt.mutable_color()->set_r(color_array.at(2));
    txt.mutable_color()->set_a(color_array.at(3));

    txt.set_font_size(font_size);
    txt.set_text(content);
    txt.set_billboard(need_billboard);
}

void sphereConvertor(const rina::common::Curve &curve, double offset_x, double offset_y,
                     double altitude, bool front_end, const std::array<float, 4> &color_array,
                     double size, ::foxglove::SpherePrimitive &sphere) {
    sphere.mutable_color()->set_b(color_array.at(0));
    sphere.mutable_color()->set_g(color_array.at(1));
    sphere.mutable_color()->set_r(color_array.at(2));
    sphere.mutable_color()->set_a(color_array.at(3));
    sphere.mutable_size()->set_x(size);
    sphere.mutable_size()->set_y(size);
    sphere.mutable_size()->set_z(size);
    if (front_end) {
        sphere.mutable_pose()->mutable_position()->set_x(curve.point().at(0).x() - offset_x);
        sphere.mutable_pose()->mutable_position()->set_y(curve.point().at(0).y() - offset_y);
    } else {
        sphere.mutable_pose()->mutable_position()->set_x(
            curve.point().at(curve.point_size() - 1).x() - offset_x);
        sphere.mutable_pose()->mutable_position()->set_y(
            curve.point().at(curve.point_size() - 1).y() - offset_y);
    }
    sphere.mutable_pose()->mutable_position()->set_z(altitude);
}

void sphereConvertor(const Vector3d &point, const std::array<float, 4> &color_array, double size,
                     ::foxglove::SpherePrimitive &sphere) {
    sphere.mutable_pose()->mutable_position()->set_x(point[0]);
    sphere.mutable_pose()->mutable_position()->set_y(point[1]);
    sphere.mutable_pose()->mutable_position()->set_z(point[2]);

    sphere.mutable_color()->set_b(color_array.at(0));
    sphere.mutable_color()->set_g(color_array.at(1));
    sphere.mutable_color()->set_r(color_array.at(2));
    sphere.mutable_color()->set_a(color_array.at(3));

    sphere.mutable_size()->set_x(size);
    sphere.mutable_size()->set_y(size);
    sphere.mutable_size()->set_z(size);
}

void cubeConvertor(const rina::common::Curve &curve, double offset_x, double offset_y,
                   double altitude, bool front_end, const std::array<float, 4> &color_array,
                   double size, ::foxglove::CubePrimitive &cube) {
    cube.mutable_color()->set_b(color_array.at(0));
    cube.mutable_color()->set_g(color_array.at(1));
    cube.mutable_color()->set_r(color_array.at(2));
    cube.mutable_color()->set_a(color_array.at(3));
    cube.mutable_size()->set_x(size);
    cube.mutable_size()->set_y(size);
    cube.mutable_size()->set_z(1);
    if (front_end) {
        cube.mutable_pose()->mutable_position()->set_x(curve.point().at(0).x() - offset_x);
        cube.mutable_pose()->mutable_position()->set_y(curve.point().at(0).y() - offset_y);
    } else {
        cube.mutable_pose()->mutable_position()->set_x(
            curve.point().at(curve.point_size() - 1).x() - offset_x);
        cube.mutable_pose()->mutable_position()->set_y(
            curve.point().at(curve.point_size() - 1).y() - offset_y);
    }
    cube.mutable_pose()->mutable_position()->set_z(altitude);
}

void cubeConvertor(const rina::common::Curve &curve, double offset_x, double offset_y,
                   double altitude, bool front_end, const std::array<float, 4> &color_array,
                   double length, double width, ::foxglove::CubePrimitive &cube) {
    cube.mutable_color()->set_b(color_array.at(0));
    cube.mutable_color()->set_g(color_array.at(1));
    cube.mutable_color()->set_r(color_array.at(2));
    cube.mutable_color()->set_a(color_array.at(3));
    cube.mutable_size()->set_x(length);
    cube.mutable_size()->set_y(width);
    cube.mutable_size()->set_z(1);
    if (front_end) {
        cube.mutable_pose()->mutable_position()->set_x(curve.point().at(0).x() - offset_x);
        cube.mutable_pose()->mutable_position()->set_y(curve.point().at(0).y() - offset_y);
    } else {
        cube.mutable_pose()->mutable_position()->set_x(
            curve.point().at(curve.point_size() - 1).x() - offset_x);
        cube.mutable_pose()->mutable_position()->set_y(
            curve.point().at(curve.point_size() - 1).y() - offset_y);
    }
    cube.mutable_pose()->mutable_position()->set_z(altitude);
}

void cubeConvertor(const Vector3d &point, const std::array<float, 4> &color_array, double size,
                   ::foxglove::CubePrimitive &cube, const double *heading) {
    if (heading != nullptr) {
        Eigen::AngleAxisd a = Eigen::AngleAxisd(*heading, Eigen::Vector3d::UnitZ());
        Eigen::Quaterniond q(a);
        cube.mutable_pose()->mutable_orientation()->set_x(q.x());
        cube.mutable_pose()->mutable_orientation()->set_y(q.y());
        cube.mutable_pose()->mutable_orientation()->set_z(q.z());
        cube.mutable_pose()->mutable_orientation()->set_w(q.w());
    }
    cube.mutable_pose()->mutable_position()->set_x(point[0]);
    cube.mutable_pose()->mutable_position()->set_y(point[1]);
    cube.mutable_pose()->mutable_position()->set_z(point[2]);

    cube.mutable_color()->set_b(color_array.at(0));
    cube.mutable_color()->set_g(color_array.at(1));
    cube.mutable_color()->set_r(color_array.at(2));
    cube.mutable_color()->set_a(color_array.at(3));

    cube.mutable_size()->set_x(size);
    cube.mutable_size()->set_y(size);
    cube.mutable_size()->set_z(1);
}

void cubeConvertor(const Vector3d &point, const std::array<float, 4> &color_array, double length,
                   double width, ::foxglove::CubePrimitive &cube, const double *heading) {
    if (heading != nullptr) {
        Eigen::AngleAxisd a = Eigen::AngleAxisd(*heading, Eigen::Vector3d::UnitZ());
        Eigen::Quaterniond q(a);
        cube.mutable_pose()->mutable_orientation()->set_x(q.x());
        cube.mutable_pose()->mutable_orientation()->set_y(q.y());
        cube.mutable_pose()->mutable_orientation()->set_z(q.z());
        cube.mutable_pose()->mutable_orientation()->set_w(q.w());
    }
    cube.mutable_pose()->mutable_position()->set_x(point[0]);
    cube.mutable_pose()->mutable_position()->set_y(point[1]);
    cube.mutable_pose()->mutable_position()->set_z(point[2]);

    cube.mutable_color()->set_b(color_array.at(0));
    cube.mutable_color()->set_g(color_array.at(1));
    cube.mutable_color()->set_r(color_array.at(2));
    cube.mutable_color()->set_a(color_array.at(3));

    cube.mutable_size()->set_x(length);
    cube.mutable_size()->set_y(width);
    cube.mutable_size()->set_z(1);
}

void calculateParalle(
    const google::protobuf::RepeatedPtrField<rina::perception::LinePoint> &raw_line,
    google::protobuf::RepeatedPtrField<rina::perception::LinePoint> &paralle_line,
    double distance) {
    for (int i = 0; i < raw_line.size() - 1; i++) {
        rina::perception::LinePoint p1 = raw_line[i];
        rina::perception::LinePoint p2 = raw_line[(i + 1) % raw_line.size()];

        double dx = p2.point().x() - p1.point().x();
        double dy = p2.point().y() - p1.point().y();
        double length = sqrt(dx * dx + dy * dy);

        dx /= length;
        dy /= length;

        rina::perception::LinePoint offset;
        offset.mutable_point()->set_x(-dy * distance);
        offset.mutable_point()->set_y(dx * distance);

        rina::perception::LinePoint *parallelPoint1 = paralle_line.Add();
        parallelPoint1->mutable_point()->set_x(p1.point().x() + offset.point().x());
        parallelPoint1->mutable_point()->set_y(p1.point().y() + offset.point().y());
        parallelPoint1->mutable_point()->set_z(p1.point().z());

        rina::perception::LinePoint *parallelPoint2 = paralle_line.Add();
        parallelPoint2->mutable_point()->set_x(p2.point().x() + offset.point().x());
        parallelPoint2->mutable_point()->set_y(p2.point().y() + offset.point().y());
        parallelPoint2->mutable_point()->set_z(p2.point().z());
    }
}

void calculateParalle(const rina::common::Curve &raw_line, rina::common::Curve &paralle_line,
                      double distance) {
    for (int i = 0; i < raw_line.point().size() - 1; i++) {
        rina::common::PointENU p1 = raw_line.point()[i];
        rina::common::PointENU p2 = raw_line.point()[(i + 1) % raw_line.point().size()];

        double dx = p2.x() - p1.x();
        double dy = p2.y() - p1.y();
        double length = sqrt(dx * dx + dy * dy);

        dx /= length;
        dy /= length;

        rina::common::PointENU offset;
        offset.set_x(-dy * distance);
        offset.set_y(dx * distance);

        rina::common::PointENU *parallelPoint1 = paralle_line.mutable_point()->Add();
        parallelPoint1->set_x(p1.x() + offset.x());
        parallelPoint1->set_y(p1.y() + offset.y());
        parallelPoint1->set_z(p1.z());

        rina::common::PointENU *parallelPoint2 = paralle_line.mutable_point()->Add();
        parallelPoint2->set_x(p2.x() + offset.x());
        parallelPoint2->set_y(p2.y() + offset.y());
        parallelPoint2->set_z(p2.z());
    }
}

bool getDashed(const rina::wm::LaneBoundary &lb) {
    if (lb.boundary_type_size() == 0) {
        return false;
    }
    if (lb.boundary_type().at(0).types().at(0) == rina::wm::LaneBoundaryType::DOTTED_YELLOW ||
        lb.boundary_type().at(0).types().at(0) == rina::wm::LaneBoundaryType::DOTTED_WHITE) {
        return true;
    }
    return false;
}

void getColorAndThickness(const rina::wm::LaneBoundary &lb, std::array<float, 4> &color,
                          double &thickness) {
    if (lb.boundary_type_size() == 0) {
        color = {1.0, 1.0, 1.0, 1.0}, thickness = 0.1;
    }
    switch (lb.boundary_type().at(0).types().at(0)) {
        case rina::wm::LaneBoundaryType::DOTTED_WHITE:
        case rina::wm::LaneBoundaryType::SOLID_WHITE:
            color = {1.0, 1.0, 1.0, 1.0}, thickness = 0.1;
        case rina::wm::LaneBoundaryType::DOTTED_YELLOW:
        case rina::wm::LaneBoundaryType::SOLID_YELLOW:
        case rina::wm::LaneBoundaryType::DOUBLE_YELLOW:
            color = {0.0, 1.0, 1.0, 1.0}, thickness = 0.1;
        case rina::wm::LaneBoundaryType::CURB:
            color = {1.0, 0.0, 0.0, 1.0}, thickness = 0.2;
        default:
            color = {0.0, 0.0, 0.0, 1.0}, thickness = 0.1;
    }
}

Eigen::Quaterniond calculateQuaternionFromPoints(const rina::perception::LinePoint &p1,
                                                 const rina::perception::LinePoint &p2) {
    Eigen::Vector3d P1(p1.point().x(), p1.point().y(), p1.point().z());
    Eigen::Vector3d P2(p2.point().x(), p2.point().y(), p2.point().z());
    Eigen::Vector3d diff = P2 - P1;
    Eigen::Quaterniond q =
        Eigen::Quaterniond::FromTwoVectors(Eigen::Vector3d::UnitX(), diff.normalized());
    return q;
}

Eigen::Quaterniond calculateQuaternionFromPoints(const rina::common::PointENU &p1,
                                                 const rina::common::PointENU &p2) {
    Eigen::Vector3d P1(p1.x(), p1.y(), p1.z());
    Eigen::Vector3d P2(p2.x(), p2.y(), p2.z());
    Eigen::Vector3d diff = P2 - P1;
    Eigen::Quaterniond q =
        Eigen::Quaterniond::FromTwoVectors(Eigen::Vector3d::UnitX(), diff.normalized());
    return q;
}

}  // namespace foxglove
}  // namespace slt_plan