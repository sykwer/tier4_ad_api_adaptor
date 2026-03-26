// Copyright 2021 TIER IV, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef IV_MSGS_HPP_
#define IV_MSGS_HPP_

#include <agnocast/agnocast.hpp>
#include <rclcpp/rclcpp.hpp>

#include <autoware_adapi_v1_msgs/msg/mrm_state.hpp>
#include <autoware_perception_msgs/msg/tracked_objects.hpp>
#include <autoware_planning_msgs/msg/trajectory.hpp>
#include <autoware_system_msgs/msg/autoware_state.hpp>
#include <autoware_vehicle_msgs/msg/control_mode_report.hpp>
#include <tier4_perception_msgs/msg/dynamic_object_array.hpp>
#include <tier4_planning_msgs/msg/trajectory.hpp>
#include <tier4_system_msgs/msg/autoware_state.hpp>

namespace internal_api
{
class IVMsgs : public agnocast::Node
{
public:
  explicit IVMsgs(const rclcpp::NodeOptions & options);

private:
  using EmergencyStateInput = autoware_adapi_v1_msgs::msg::MrmState;
  using AutowareStateInput = autoware_system_msgs::msg::AutowareState;
  using AutowareStateOutput = tier4_system_msgs::msg::AutowareState;
  agnocast::Subscription<EmergencyStateInput>::SharedPtr sub_emergency_;
  agnocast::Subscription<AutowareStateInput>::SharedPtr sub_state_;
  agnocast::Publisher<AutowareStateOutput>::SharedPtr pub_state_;

  using TrajectoryInput = autoware_planning_msgs::msg::Trajectory;
  using TrajectoryOutput = tier4_planning_msgs::msg::Trajectory;
  agnocast::Subscription<TrajectoryInput>::SharedPtr sub_trajectory_;
  agnocast::Publisher<TrajectoryOutput>::SharedPtr pub_trajectory_;

  using TrackedObjectsInput = autoware_perception_msgs::msg::TrackedObjects;
  using DynamicObjectsOutput = tier4_perception_msgs::msg::DynamicObjectArray;
  agnocast::Subscription<TrackedObjectsInput>::SharedPtr sub_tracked_objects_;
  agnocast::Publisher<DynamicObjectsOutput>::SharedPtr pub_dynamic_objects_;

  void onState(const agnocast::ipc_shared_ptr<const AutowareStateInput> & message);
  void onEmergency(const agnocast::ipc_shared_ptr<const EmergencyStateInput> & message);
  void onTrajectory(const agnocast::ipc_shared_ptr<const TrajectoryInput> & message);
  void onTrackedObjects(const agnocast::ipc_shared_ptr<const TrackedObjectsInput> & message);

  bool is_emergency_;
};

}  // namespace internal_api

#endif  // IV_MSGS_HPP_
