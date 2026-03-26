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

#ifndef ROUTE_DISTANCE_HPP_
#define ROUTE_DISTANCE_HPP_

#include <agnocast/agnocast.hpp>
#include <rclcpp/rclcpp.hpp>

#include <autoware_internal_debug_msgs/msg/float64_stamped.hpp>
#include <tier4_external_api_msgs/msg/route_distance.hpp>

namespace tier4_autoware_api_extension
{

using ExternalMessage = tier4_external_api_msgs::msg::RouteDistance;
using InternalMessage = autoware_internal_debug_msgs::msg::Float64Stamped;

class RouteDistance : public agnocast::Node
{
public:
  explicit RouteDistance(const rclcpp::NodeOptions & options);

private:
  void on_message(const agnocast::ipc_shared_ptr<const InternalMessage> & internal);
  agnocast::Subscription<InternalMessage>::SharedPtr sub_route_distance_;
  agnocast::Publisher<ExternalMessage>::SharedPtr pub_route_distance_;
};

}  // namespace tier4_autoware_api_extension

#endif  // ROUTE_DISTANCE_HPP_
