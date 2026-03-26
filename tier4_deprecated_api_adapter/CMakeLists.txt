cmake_minimum_required(VERSION 3.14)
project(tier4_deprecated_api_adapter)

find_package(autoware_cmake REQUIRED)
autoware_package()

find_package(agnocastlib REQUIRED)
find_package(agnocast_components REQUIRED)

ament_auto_add_library(${PROJECT_NAME} SHARED
  src/autoware_engage.cpp
  src/manual_control.cpp
  src/manual_status.cpp
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "tier4_deprecated_api_adapter::AutowareEngage"
  EXECUTABLE autoware_engage_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "tier4_deprecated_api_adapter::ManualControl"
  EXECUTABLE manual_control_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "tier4_deprecated_api_adapter::ManualStatus"
  EXECUTABLE manual_status_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

ament_auto_package(INSTALL_TO_SHARE launch)
