
#pragma once

#include "eigen3/Eigen/Geometry"

#include <fstream>
#include <string>

// #include "slam_common/coordinate/projection.h"
#include "include/foxglove/utility.h"
// #include "slam_common/gnss_util/enu_transformer.h"
#include "include/time_type.h"
#include "include/types.h"
#include "rina_messages/msgs/foxglove/FrameTransform.pb.h"
#include "rina_messages/msgs/foxglove/Pose.pb.h"
#include "rina_messages/msgs/foxglove/SceneUpdate.pb.h"
#include "rina_messages/msgs/perception/perception_obstacle.pb.h"
#include "rina_messages/msgs/perception/perception_road.pb.h"
#include "rina_messages/msgs/world_model/world_model.pb.h"

namespace slt_plan {

namespace foxglove {

using slt_plan::kinematics::Vector3d;

/**
 * @description: Convert header of sceneEntity
 * @param timestamp The timestamp of sceneEntity
 * @param frame_id The frame_id of sceneEntity
 * @param id The id of sceneEntity
 * @param entity The sceneEntity being converted
 * @return void
 */
void sceneEntityHeaderConvertor(const double timestamp, const std::string& frame_id,
                                const std::string& id, ::foxglove::SceneEntity& entity);

/**
 * @description: Convert a sceneEntity for ego
 * @param timestamp The timestamp of scene
 * @param enable_decorated Whether to enable decorated model
 * @param vis_radius Radius of a circle to visualize distance
 * @param frame_id The frame id
 * @param scene The SceneUpdate to Convert
 * @return void
 */
void sceneEntityEgoConvertor(const double timestamp, const std::string& frame_id,
                             const google::protobuf::RepeatedField<double> vis_radius,
                             ::foxglove::SceneUpdate& scene);

/**
 * @description: Convert a sceneEntity for PerceptionMap
 * @param timestamp The timestamp of scene
 * @param road The input perception message of road
 * @param frame_id The frame id
 * @param scene The SceneUpdate to Convert
 * @return void
 */
void sceneEntityPerceptionMapConvertor(const double timestamp,
                                       const rina::perception::PerceptionRoad& road,
                                       const std::string& frame_id, ::foxglove::SceneUpdate& scene);

/**
 * @description: Convert a sceneEntity for PerceptionObstacles
 * @param timestamp The timestamp of scene
 * @param obs The input tracked obstacles message
 * @param frame_id The frame id
 * @param color_array The color of obstacles
 * @param scene The SceneUpdate to Convert
 * @return void
 */
void sceneEntityObstacleConvertor(const double& timestamp,
                                  const rina::perception::PerceptionObstacles& obs,
                                  const std::string& frame_id, ::foxglove::SceneUpdate& scene);

/**
 * @description: Convert a sceneEntity for WorldModel
 * @param timestamp The timestamp of scene
 * @param world_model The input WorldModel message
 * @param offset_x The x-axis offset of points
 * @param offset_y The x-axis offset of points
 * @param altitude The height of points
 * @param enable_decorated Whether to enable decorat
 * @param frame_id The frame id
 * @param utm_zone The utm_zone
 * @param enu_trans The class for local coordinate transformation
 * @param scene The SceneUpdate being converted
 * @param show_index The options of visualization, 0 for wmroadedge, wmstopline, wmlaneline, 1 for
 * wmroad
 * @param presuc Whether to print the predecessor and successor of lane
 * @param neighbor_forward Whether to print the neighbor forward of left and right laneline
 * @return void
 */
// void sceneEntityWorldModelConvertor(
//     const double timestamp, const rina::wm::WorldModel world_model,
//     const double offset_x, const double offset_y, const double altitude,
//     bool enable_decorated, const std::string& frame_id,
//     const gnss_utils::ENUTransformer& enu_trans, ::foxglove::SceneUpdate& scene,
//     bool debiasing = false, int show_index = 1, bool presuc = true,
//     bool neighbor_forward = false);

/**
 * @description: Convert a circle formed by discrete points
 * @param offset_x The x-axis offset of points
 * @param offset_y The y-axis offset of points
 * @param step_angle The angle interval of points
 * @param altitude The height of the points
 * @param line The circleLine being converted
 * @return void
 */
void circleLineConvertor(double offset_x, double offset_y, double radius, double step_angle,
                         double altitude, ::foxglove::LinePrimitive& line);

/**
 * @description: Convert a line formed with linetype list or strip
 * @param curve The input point chain
 * @param offset_x The x-axis offset of points
 * @param offset_y The y-axis offset of points
 * @param altitude The height of the points
 * @param is_dashed The linetype of LinePrimitive
 * @param enable_decorated Whether to enable decorat
 * @param color_array The color of LinePrimitive
 * @param thickness The thickness of LinePrimitive
 * @param line The LinePrimitive being converted
 * @return void
 */
void lineConvertor(const rina::common::Curve& curve, double offset_x, double offset_y,
                   double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4>& color_array, double thickness,
                   ::foxglove::LinePrimitive& line);

void lineConvertor(const std::vector<rina::common::PointENU>& points, double offset_x,
                   double offset_y, double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4>& color_array, double thickness,
                   ::foxglove::LinePrimitive& line);

void lineConvertor(const std::vector<Vector3d>& points, double offset_x, double offset_y,
                   double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4>& color_array, double thickness,
                   ::foxglove::LinePrimitive& line);

void lineConvertor(const google::protobuf::RepeatedPtrField<rina::perception::LinePoint>& curve,
                   bool is_dashed, bool enable_decorated, const std::array<float, 4>& color_array,
                   double thickness, ::foxglove::LinePrimitive& line);

void lineConvertor(const std::vector<rina::common::Point3D>& points, double offset_x,
                   double offset_y, double altitude, bool is_dashed, bool enable_decorated,
                   const std::array<float, 4>& color_array, double thickness,
                   ::foxglove::LinePrimitive& line);

void lineConvertor(const google::protobuf::RepeatedPtrField<rina::common::Point3D>& curve,
                   double offset_x, double offset_y, double altitude, bool is_dashed,
                   bool enable_decorated, const std::array<float, 4>& color_array, double thickness,
                   ::foxglove::LinePrimitive& line);

/**
 * @description: Convert a txt for description
 * @param curve The input point chain
 * @param offset_x The x-axis offset of points
 * @param offset_y The y-axis offset of points
 * @param altitude The height of the points
 * @param is_dotted The linetype of LinePrimitive
 * @param color_array The color of LinePrimitive
 * @param thickness The thickness of LinePrimitive
 * @param line The LinePrimitive being converted
 * @return void
 */
void txtConvertor(const rina::common::Curve& curve, double offset_x, double offset_y,
                  double altitude, const std::array<float, 4>& color_array, double font_size,
                  const std::string& content, bool need_billboard, ::foxglove::TextPrimitive& txt,
                  std::string txt_location = "center");

/**
 * @description: Convert a txt for description
 * @param point The coordinate of point
 * @param color_array The color of TextPrimitive
 * @param font_size The font size of TextPrimitive
 * @param content The content of TextPrimitive
 * @param need_billboard whether needs billboard
 * @param txt The TextPrimitive being converted
 * @return void
 */
void txtConvertor(const kinematics::Vector3d& point, const std::array<float, 4>& color_array,
                  double font_size, const std::string& content, bool need_billboard,
                  ::foxglove::TextPrimitive& txt);

/**
 * @description: Convert a sphere for visualization
 * @param curve The input point chain
 * @param offset_x The x-axis offset of sphere
 * @param offset_y The y-axis offset of sphere
 * @param altitude The height of the sphere
 * @param front_end The position of the sphere on the point chain
 * @param color_array The color of sphere
 * @param size The size of sphere
 * @param sphere The SpherePrimitive being converted
 * @return void
 */
void sphereConvertor(const rina::common::Curve& curve, double offset_x, double offset_y,
                     double altitude, bool front_end, const std::array<float, 4>& color_array,
                     double size, ::foxglove::SpherePrimitive& sphere);

/**
 * @description: Convert a sphere for description
 * @param point The coordinate of point
 * @param color_array The color of sphere
 * @param size The size of sphere
 * @param sphere The SpherePrimitive being converted
 * @return void
 */
void sphereConvertor(const Vector3d& point, const std::array<float, 4>& color_array, double size,
                     ::foxglove::SpherePrimitive& sphere);

/**
 * @description: Convert a cube for visualization
 * @param curve The input point chain
 * @param offset_x The x-axis offset of cube
 * @param offset_y The y-axis offset of cube
 * @param altitude The height of the cube
 * @param front_end The position of the cube on the point chain
 * @param color_array The color of cube
 * @param size The size of cube
 * @param cube The CubePrimitive being converted
 * @return void
 */
void cubeConvertor(const rina::common::Curve& curve, double offset_x, double offset_y,
                   double altitude, bool front_end, const std::array<float, 4>& color_array,
                   double size, ::foxglove::CubePrimitive& cube);

/**
 * @description: Convert a cube for visualization
 * @param curve The input point chain
 * @param offset_x The x-axis offset of cube
 * @param offset_y The y-axis offset of cube
 * @param altitude The height of the cube
 * @param front_end The position of the cube on the point chain
 * @param color_array The color of cube
 * @param size The size of cube
 * @param cube The CubePrimitive being converted
 * @return void
 */
void cubeConvertor(const rina::common::Curve& curve, double offset_x, double offset_y,
                   double altitude, bool front_end, const std::array<float, 4>& color_array,
                   double length, double width, ::foxglove::CubePrimitive& cube);
/**
 * @description: Convert a cube for description
 * @param point The coordinate of point
 * @param color_array The color of cube
 * @param size The size of cube
 * @param cube The CubePrimitive being converted
 * @return void
 */
void cubeConvertor(const Vector3d& point, const std::array<float, 4>& color_array, double length,
                   double width, ::foxglove::CubePrimitive& cube, const double* heading = nullptr);
/**
 * @description: Convert a cube for description
 * @param point The coordinate of point
 * @param color_array The color of cube
 * @param size The size of cube
 * @param cube The CubePrimitive being converted
 * @return void
 */
void cubeConvertor(const Vector3d& point, const std::array<float, 4>& color_array, double size,
                   ::foxglove::CubePrimitive& cube, const double* heading = nullptr);

/**
 * @description: Generate a point chain parallel to the input point chain
 * @param raw_line The input point chain
 * @param paralle_line The point chain to generate
 * @param distance The distance between two parallel lines
 * @return void
 */
void calculateParalle(
    const google::protobuf::RepeatedPtrField<rina::perception::LinePoint>& raw_line,
    google::protobuf::RepeatedPtrField<rina::perception::LinePoint>& paralle_line, double distance);

void calculateParalle(const rina::common::Curve& raw_line, rina::common::Curve& paralle_line,
                      double distance);

/**
 * @description: Get the linetype of LaneBoundary
 * @param lb The LaneBoundary to check
 * @return Whether the linetype is dashed
 */
bool getDashed(const rina::wm::LaneBoundary& lb);

/**
 * @description: Get the color and thickness of LaneBoundary
 * @param lb The LaneBoundary to check
 * @param color Variable used to store LaneBoundary color
 * @param thickness Variable used to store LaneBoundary thickness
 * @return void
 */
void getColorAndThickness(const rina::wm::LaneBoundary& lb, std::array<float, 4>& color,
                          double& thickness);

/**
 * @description: Calculate the quaternion representing the rotation from one point to another.
 * @param p1 The first point in the line segment
 * @param p2 The second point in the line segment
 * @return Eigen::Quaterniond The quaternion representing the rotation from p1 to p2
 */
Eigen::Quaterniond calculateQuaternionFromPoints(const rina::perception::LinePoint& p1,
                                                 const rina::perception::LinePoint& p2);

Eigen::Quaterniond calculateQuaternionFromPoints(const rina::common::PointENU& p1,
                                                 const rina::common::PointENU& p2);

}  // namespace foxglove
}  // namespace slt_plan