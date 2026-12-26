cmake_minimum_required(VERSION 3.20)
project(target_tracker_demo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(mock_detector_node src/mock_detector_node.cpp)

target_link_libraries(mock_detector_node PUBLIC
  rclcpp::rclcpp
  geometry_msgs::geometry_msgs
)

install(TARGETS
  mock_detector_node
  DESTINATION lib/${PROJECT_NAME}
)

add_executable(tracker_node src/tracker_node.cpp)

target_link_libraries(tracker_node PUBLIC
  rclcpp::rclcpp
  geometry_msgs::geometry_msgs
)

install(TARGETS
  tracker_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)


if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
