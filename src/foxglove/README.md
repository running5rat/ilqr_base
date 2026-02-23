## Foxglove websocket interface

### Overview

The package wraps around the reference implementation of [Foxglove websocket server](https://github.com/foxglove/ws-protocol/tree/main/cpp). By using the server, the user can communicate with Foxglove application for visualization in the format of Protobuf messages. Specifically, the package consists of 

- Core functionalities: `foxglove_server.cpp/h` wraps around `server.hpp` and provide convenient interfaces.
- Protobuf schemas (in `proto` folder) officially supported by Foxglove .
- Utility functions (in `utility.cpp/h`) to make creating Protobuf messages easier, such as setting message timestamps and constructing 6 DoF pose/image/pointcloud messages.


### Usage

The server depends on several header-only libraries (TODO: add in dockerfile?):

```bash
# in docker bash
apt install libasio-dev libwebsocketpp-dev nlohmann-json3-dev
```
You also need to set Foxglove to use the Foxglove Websocket data source and set the port properly.


#### Add dependency

After installing the library, in the project that you want to use the visualization function:

```cmake
find_package(hx_slam_common_foxglove REQUIRED)
# ... create <your-target>
target_link_libraries(<your-target> ... hx_slam_common_foxglove ...)
```
#### In your code


Below is a simple outline of how to use the library in your code. You can also check the tests in `common/unit_test/foxglove` for example usages.

Include necessary headers for the server itself and the messages you needed:

```cpp
// header for server
#include "slam_common/foxglove/foxglove_server.h"
// header(s) for the messages needed
#include "slam_common/foxglove/proto/SceneUpdate.pb.h"
#include "slam_common/foxglove/proto/CompressedImage.pb.h"
#include "slam_common/foxglove/proto/PointCloud.pb.h"

namespace fg_msg = ::foxglove  // namespace for proto messages
namespace fg = ::slt_plan::foxglove  // namespace for ther server
```

Start the server. This will run the server on another thread:

```cpp
// start the server: you can also specify the port number and server name in the constructor
fg::FoxgloveServer server;
server.Run();
// you can optionally waiting the client to connect
// std::this_thread::sleep_for(std::chrono::seconds(5));
```

Then you can send the messages that you want to visualize.  Basically, to send a message, you need to create a message, set the timestamp/frame_id/actual content, and send the message via `SendMessage`. The corresponding channel will be advertised automatically if not done before. You can also add the channel manually beforehand via `AddChannel` function.

```cpp
// publication for time pub_usec
Time pub_usec;

// send tf
Transformation3 veh_pose, T_veh_cam, T_veh_lidar;
// ... fill the above poses
server.SendTransform("veh_pose", pub_usec, veh_pose, "enu", "veh");
server.SendTransform("cam_pose", pub_usec, T_veh_cam, "veh", "cam");
server.SendTransform("lidar_pose", pub_usec, T_veh_lidar, "veh", "lidar");

// send images
cv::Mat viz_img;
// ... work on the viz_img
fg_msg::CompressedImage compressed_img;
fg::utility::SetMsgTimeStamp(pub_usec, &compressed_img);
compressed_img.set_frame_id("cam");
fg::utility::SetImgMsg(viz_img, ".jpeg", &compressed_img);
server.SendMessage("/front/compressed", pub_usec, compressed_img);

// send point cloud
PointCloudXYZIRTA::Ptr raw_pc(new PointCloudXYZIRTA);
// ... fill the raw_pc
fg_msg::PointCloud pc_msg;
fg::utility::SetMsgTimeStamp(pub_usec, &pc_msg);
pc_msg.set_frame_id("lidar");
fg::utility::SetPointCloudMsgProperties(&pc_msg);
if(fg::utility::AddPclPcToMsg(*raw_pc, 10, {200, 100, 100, 255}, &pc_msg)) {
  server.SendMessage("lidar_pc", pub_usec, pc_msg);
}
```
Note that the `SendMessage` function serializes the message, submits tasks to the server and return immediately (non-blocking). The actual execution is scheduled by the server internally.