#include "include/foxglove/foxglove_server.h"
#include "include/foxglove/server.hpp"
#include "include/foxglove/utility.h"

#include <thread>

#include "google/protobuf/util/time_util.h"

#include "include/logging.h"
#include "rina_messages/msgs/foxglove/FrameTransform.pb.h"
#include "rina_messages/msgs/foxglove/SceneUpdate.pb.h"
#include "gaea/common/log.h"

using namespace foxglove::websocketpp;

namespace slt_plan {
namespace foxglove {
FoxgloveServer::FoxgloveServer(const int port_num, const std::string& server_name)
    : server_internal_(std::make_unique<Server>(port_num, server_name))
{
#ifdef ASIO_STANDALONE
    VINFO("FoxgloveServer use standalone ASIO");
#else
    VINFO("FoxgloveServer use Boost ASIO");
#endif
  server_internal_->setSubscribeHandler(
      [&](ChannelId chanId) { VINFO("first client subscribed to " << chanId); });
  server_internal_->setUnsubscribeHandler(
      [&](ChannelId chanId) { VINFO("last client unsubscribed from " << chanId); });
}

FoxgloveServer::~FoxgloveServer() { this->Stop(); };

void FoxgloveServer::Run() {
  if (server_running_.load()) {
    AWARN<<"Server is already running.";
    return;
  }
  thread_ = std::thread(&Server::run, server_internal_.get());
  server_running_.store(true);
}

void FoxgloveServer::Stop() {
  if (!server_running_.load()) {
    VWARN("Server is not running.");
    return;
  }
  server_internal_->stop();
  thread_.join();
  server_running_.store(false);
}

ChannelId FoxgloveServer::AddChannelInternal(const ChannelInfo& info) {
  // std::unique_lock<std::shared_mutex> lock(channel_mutex_);
  ChannelId res = server_internal_->addChannel(info);
  ch_nm_to_id_.emplace(std::make_pair(info.topic, res));
  return res;
}

void FoxgloveServer::SendMsgInternal(const ChannelId ch_id, const Time nsec,
                                     const std::string& msg_str) {
  this->server_internal_->sendMessage(ch_id, static_cast<uint64_t>(nsec), msg_str);
}

// bool FoxgloveServer::SendTransform(const std::string& topic_nm, const Time& usec,
//                                    const kinematics::Transformation3& pose,
//                                    const std::string& parent_frm, const std::string& cur_frm) {
//   ::foxglove::FrameTransform tf_msg;

//   utility::SetMsgTimeStamp(usec, &tf_msg);

//   tf_msg.set_parent_frame_id(parent_frm);
//   tf_msg.set_child_frame_id(cur_frm);

//   utility::Transformation3ToPosOri(pose, tf_msg.mutable_translation(),
//                                    tf_msg.mutable_rotation());

//   SendMessage(topic_nm, usec, tf_msg);

//   return true;
// }

// bool FoxgloveServer::SendPosesInFrame(const std::string& topic_nm, const Time& usec,
//                                       ::foxglove::PosesInFrame& posesInFrame_msg,
//                                       const kinematics::Transformation3& pose,
//                                       const std::string& parent_frm) {
//   utility::SetMsgTimeStamp(usec, &posesInFrame_msg);
//   posesInFrame_msg.set_frame_id(parent_frm);
//   auto* cur_pose = posesInFrame_msg.add_poses();
//   utility::Transformation3ToPosOri(pose, cur_pose->mutable_position(),
//                                    cur_pose->mutable_orientation());
//   SendMessage(topic_nm, usec, posesInFrame_msg);

//   return true;
// }

void FoxgloveServer::DeleteAllSceneEntity(const std::string& topic_nm, const int wait_ms) {
  this->AddChannel<::foxglove::SceneUpdate>(topic_nm);
  std::this_thread::sleep_for(std::chrono::milliseconds(wait_ms));
  ::foxglove::SceneUpdate del_msg;
  auto* del = del_msg.add_deletions();
  utility::SetMsgTimeStamp(0l, del);
  del->set_type(::foxglove::SceneEntityDeletion::ALL);
  this->SendMessage(topic_nm, 0l, del_msg);
}

}  // namespace foxglove

}  // namespace slt_plan