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

#ifndef VEHICLE_STATUS_HPP_
#define VEHICLE_STATUS_HPP_

#include "agnocast/agnocast.hpp"
#include "rclcpp/rclcpp.hpp"
#include "tier4_api_utils/tier4_api_utils.hpp"

#include "autoware_control_msgs/msg/control.hpp"
#include "autoware_vehicle_msgs/msg/gear_report.hpp"
#include "autoware_vehicle_msgs/msg/hazard_lights_report.hpp"
#include "autoware_vehicle_msgs/msg/steering_report.hpp"
#include "autoware_vehicle_msgs/msg/turn_indicators_report.hpp"
#include "autoware_vehicle_msgs/msg/velocity_report.hpp"
#include "tier4_external_api_msgs/msg/vehicle_command_stamped.hpp"
#include "tier4_external_api_msgs/msg/vehicle_status_stamped.hpp"

namespace external_api
{

class VehicleStatus : public agnocast::Node
{
public:
  explicit VehicleStatus(const rclcpp::NodeOptions & options);

private:
  // ros interface for vehicle status
  agnocast::Publisher<tier4_external_api_msgs::msg::VehicleStatusStamped>::SharedPtr pub_status_;
  agnocast::TimerBase::SharedPtr timer_;
  agnocast::Subscription<autoware_vehicle_msgs::msg::VelocityReport>::SharedPtr sub_velocity_;
  agnocast::Subscription<autoware_vehicle_msgs::msg::SteeringReport>::SharedPtr sub_steering_;
  agnocast::Subscription<autoware_vehicle_msgs::msg::TurnIndicatorsReport>::SharedPtr
    sub_turn_indicators_;
  agnocast::Subscription<autoware_vehicle_msgs::msg::HazardLightsReport>::SharedPtr
    sub_hazard_lights_;
  agnocast::Subscription<autoware_vehicle_msgs::msg::GearReport>::SharedPtr sub_gear_shift_;

  // ros interface for vehicle command
  agnocast::Publisher<tier4_external_api_msgs::msg::VehicleCommandStamped>::SharedPtr pub_cmd_;
  agnocast::Subscription<autoware_control_msgs::msg::Control>::SharedPtr sub_cmd_;

  // ros callback
  void onTimer();

  // vehicle status
  agnocast::ipc_shared_ptr<const autoware_vehicle_msgs::msg::VelocityReport> velocity_;
  agnocast::ipc_shared_ptr<const autoware_vehicle_msgs::msg::SteeringReport> steering_;
  agnocast::ipc_shared_ptr<const autoware_vehicle_msgs::msg::TurnIndicatorsReport> turn_indicators_;
  agnocast::ipc_shared_ptr<const autoware_vehicle_msgs::msg::HazardLightsReport> hazard_lights_;
  agnocast::ipc_shared_ptr<const autoware_vehicle_msgs::msg::GearReport> gear_shift_;
};

}  // namespace external_api

#endif  // VEHICLE_STATUS_HPP_
