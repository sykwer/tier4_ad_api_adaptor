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

#ifndef UTILS__CLIENT_HPP_
#define UTILS__CLIENT_HPP_

#include "response.hpp"

#include <agnocast/agnocast.hpp>

#include <chrono>
#include <utility>

namespace tier4_deprecated_api_adapter::utils
{

using ResponseStatus = tier4_external_api_msgs::msg::ResponseStatus;

template <typename ServiceT>
std::pair<ResponseStatus, agnocast::ipc_shared_ptr<typename agnocast::Client<ServiceT>::ResponseT>>
sync_call(
  const typename agnocast::Client<ServiceT>::SharedPtr & client,
  const std::chrono::nanoseconds & timeout = std::chrono::seconds(2))
{
  if (!client->service_is_ready()) {
    return {response_error("Internal service is not available."), {}};
  }

  auto request = client->borrow_loaned_request();
  auto future_and_id = client->async_send_request(std::move(request));
  if (future_and_id.future.wait_for(timeout) != std::future_status::ready) {
    return {response_error("Internal service has timed out."), {}};
  }

  return {response_success(), future_and_id.future.get()};
}

}  // namespace tier4_deprecated_api_adapter::utils

#endif  // UTILS__CLIENT_HPP_
