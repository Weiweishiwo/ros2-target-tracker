# ros2-target-tracker

基于 **ROS 2 Lyrical Luth（Ubuntu 26.04）** 从零手写的目标追踪小车工程项目（持续迭代中）。

## 当前进度

- [x] **v0.1** 手写 C++ 发布/订阅节点（`mock_detector_node` + `tracker_node`），跑通 `/target_point` → `/cmd_vel` 通信与基础 P 控制 + 死区逻辑
- [x] **v0.2** 新增 Launch 一键启动与 Topic 重映射（`remappings` 接入 `turtlesim`）、动态参数调优（`kp` / `deadzone` / `linear_speed` / `max_angular_speed` 限幅 / `step` 步长），使用现代 CMake `target_link_libraries` 构建
- [ ] **v0.3** 接入 OpenCV + YOLO（ONNX Runtime）视觉检测节点，替换模拟坐标发布器，并对比 CPU / GPU 推理耗时
- [ ] **v0.4** Gazebo 仿真 / ROS 2 实车闭环联调与性能数据整理

## 效果演示（v0.2）

### 1. 动态参数调优（`linear_speed` / `kp`）

运行过程中不重启、不重新编译，通过 `ros2 param set` 将 `linear_speed` 从 `0.1` 调整为 `1.0`、`kp` 从 `0.8` 调整为 `0.4`，海龟轨迹立刻从原地小圈变为平滑 S 曲线：

![TurtleSim 动态调参前后对比](docs/turtlesim_param_tuning.png)

### 2. 角速度限幅（`max_angular_speed`）

将 `max_angular_speed` 从默认 `0.5` 调整为 `0.2`，急转弯立刻被限制成柔和的大弯：

![TurtleSim 角速度限幅对比](docs/turtlesim_angular_clamp.png)

### 3. 目标晃动步长（`step`）

运行中将 `mock_detector_node` 的 `step` 依次改为 `0.6`（加快 3 倍）和 `0.0`（冻结目标偏移）：

![TurtleSim 步长参数效果](docs/turtlesim_step_param.png)

## 环境与目录说明

- 系统：Ubuntu 26.04.1 LTS
- ROS 2：Lyrical Luth（`rclcpp` / `geometry_msgs` / `turtlesim`）
- 构建工具：`colcon` + CMake ≥ 3.20

核心文件：
```text
src/target_tracker_demo/
├── CMakeLists.txt                   # 现代 CMake 配置（target_link_libraries）
├── package.xml                      # 功能包依赖清单
├── launch/tracker_demo.launch.py    # 一键启动 3 个节点 + /cmd_vel 重映射
└── src/
    ├── mock_detector_node.cpp       # 模拟目标坐标发布（正弦水平偏移）
    └── tracker_node.cpp             # 订阅坐标 + 动态参数 P 控制 + 发布 /cmd_vel
```

## 运行方式

```bash
# 1. 在工作空间根目录编译
# （若本机 PATH 中有其他 Python 环境如 uv 的 python3.12，需指定系统 /usr/bin/python3）
cd ~/桌面/ros2_workspace
colcon build --packages-select target_tracker_demo \
  --cmake-args -DPython3_EXECUTABLE=/usr/bin/python3 -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

# 2. 加载环境并一键启动（模拟检测 + 追踪控制 + TurtleSim）
source install/setup.bash
ros2 launch target_tracker_demo tracker_demo.launch.py
```

在另一个终端中实时调参：

```bash
# 查看和修改追踪控制参数
ros2 param list /tracker_node
ros2 param set /tracker_node linear_speed 1.0
ros2 param set /tracker_node kp 0.4
ros2 param set /tracker_node max_angular_speed 0.2

# 修改模拟目标晃动速度（0.0 为冻结）
ros2 param set /mock_detector_node step 0.6
ros2 param set /mock_detector_node step 0.0
```
