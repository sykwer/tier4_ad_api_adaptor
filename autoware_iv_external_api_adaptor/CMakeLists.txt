cmake_minimum_required(VERSION 3.14)
project(autoware_iv_external_api_adaptor)

find_package(autoware_cmake REQUIRED)
autoware_package()

find_package(agnocastlib REQUIRED)
find_package(agnocast_components REQUIRED)

ament_auto_add_library(${PROJECT_NAME} SHARED
  src/calibration_status.cpp
  src/cpu_usage.cpp
  src/diagnostics.cpp
  src/door.cpp
  src/emergency.cpp
  src/engage.cpp
  src/fail_safe_state.cpp
  src/initial_pose.cpp
  src/localization_score.cpp
  src/map.cpp
  src/metadata_packages.cpp
  src/operator.cpp
  src/rosbag_logging_mode.cpp
  src/route.cpp
  src/rtc_controller.cpp
  src/service.cpp
  src/start.cpp
  src/system_monitor.cpp
  src/vehicle_status.cpp
  src/velocity.cpp
  src/version.cpp
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::CalibrationStatus"
  EXECUTABLE calibration_status_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::CpuUsage"
  EXECUTABLE cpu_usage_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Diagnostics"
  EXECUTABLE diagnostics_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Door"
  EXECUTABLE door_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Emergency"
  EXECUTABLE emergency_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Engage"
  EXECUTABLE engage_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::FailSafeState"
  EXECUTABLE fail_safe_state_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::InitialPose"
  EXECUTABLE initial_pose_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::LocalizationScore"
  EXECUTABLE localization_score_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Map"
  EXECUTABLE map_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::MetadataPackages"
  EXECUTABLE metadata_packages_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Operator"
  EXECUTABLE operator_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::RosbagLoggingMode"
  EXECUTABLE rosbag_logging_mode_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Route"
  EXECUTABLE route_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::RTCController"
  EXECUTABLE rtc_controller_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Service"
  EXECUTABLE service_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Start"
  EXECUTABLE start_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::SystemMonitor"
  EXECUTABLE system_monitor_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::VehicleStatus"
  EXECUTABLE vehicle_status_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Velocity"
  EXECUTABLE velocity_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

agnocast_components_register_node(${PROJECT_NAME}
  PLUGIN "external_api::Version"
  EXECUTABLE version_node
  EXECUTOR AgnocastOnlyCallbackIsolatedExecutor
)

ament_auto_package(INSTALL_TO_SHARE launch)
