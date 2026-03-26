cmake_minimum_required(VERSION 3.14)
project(autoware_iv_internal_api_adaptor)

find_package(autoware_cmake REQUIRED)
autoware_package()

find_package(agnocastlib REQUIRED)
find_package(agnocast_components REQUIRED)

ament_auto_add_library(${PROJECT_NAME} SHARED
  src/iv_msgs.cpp
  src/operator.cpp
  src/velocity.cpp
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "internal_api::IVMsgs"
  EXECUTABLE iv_msgs_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "internal_api::Operator"
  EXECUTABLE operator_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "internal_api::Velocity"
  EXECUTABLE velocity_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

ament_auto_package(INSTALL_TO_SHARE launch)
