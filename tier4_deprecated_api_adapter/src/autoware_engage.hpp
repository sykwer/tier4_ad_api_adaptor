// Copyright 2025 TIER IV, Inc.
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

#ifndef AUTOWARE_ENGAGE_HPP_
#define AUTOWARE_ENGAGE_HPP_

#include <agnocast/agnocast.hpp>
#include <rclcpp/rclcpp.hpp>

#include <autoware_adapi_v1_msgs/msg/operation_mode_state.hpp>
#include <autoware_adapi_v1_msgs/srv/change_operation_mode.hpp>
#include <tier4_external_api_msgs/msg/engage_status.hpp>
#include <tier4_external_api_msgs/srv/engage.hpp>

namespace tier4_deprecated_api_adapter
{

using EngageService = tier4_external_api_msgs::srv::Engage;
using EngageStatus = tier4_external_api_msgs::msg::EngageStatus;
using ChangeOperationMode = autoware_adapi_v1_msgs::srv::ChangeOperationMode;
using OperationModeState = autoware_adapi_v1_msgs::msg::OperationModeState;

class AutowareEngage : public agnocast::Node
{
public:
  explicit AutowareEngage(const rclcpp::NodeOptions & options);

private:
  // TIER IV API
  agnocast::Publisher<EngageStatus>::SharedPtr pub_engage_;
  agnocast::Service<EngageService>::SharedPtr srv_engage_;

  // AD API
  rclcpp::CallbackGroup::SharedPtr callback_group_;
  agnocast::Subscription<OperationModeState>::SharedPtr sub_operation_mode_state_;
  agnocast::Client<ChangeOperationMode>::SharedPtr cli_change_stop_mode_;
  agnocast::Client<ChangeOperationMode>::SharedPtr cli_change_autonomous_mode_;
  agnocast::Client<ChangeOperationMode>::SharedPtr cli_enable_autoware_control_;
  agnocast::Client<ChangeOperationMode>::SharedPtr cli_disable_autoware_control_;

  // Callbacks.
  void on_state(const agnocast::ipc_shared_ptr<const OperationModeState> & msg);
  void on_engage(
    const agnocast::ipc_shared_ptr<const agnocast::Service<EngageService>::RequestT> & req,
    agnocast::ipc_shared_ptr<agnocast::Service<EngageService>::ResponseT> & res);

  bool autoware_control_change_;
  OperationModeState state_;
};

}  // namespace tier4_deprecated_api_adapter

#endif  // AUTOWARE_ENGAGE_HPP_
