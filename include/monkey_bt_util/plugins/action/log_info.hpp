#ifndef MONKEY_BT_UTIL__LOG_INFO_HPP_
#define MONKEY_BT_UTIL__LOG_INFO_HPP_

#include "rclcpp/rclcpp.hpp"
#include "behaviortree_cpp/action_node.h"
#include "behaviortree_ros2/ros_node_params.hpp"

namespace monkey_bt_util
{

// SyncActionNode (synchronous action) with an input port.
// Logs "message" on the BT host node's logger when registered with
// RosNodeParams, otherwise on rclcpp::get_logger("LogInfo").
class LogInfo : public BT::SyncActionNode
{

public:
  // Constructor (plain BT registration): logs on rclcpp::get_logger("LogInfo")
  LogInfo(const std::string& name, const BT::NodeConfig& config);

  // Constructor (ROS registration): logs on the logger of params.nh,
  // falling back to rclcpp::get_logger("LogInfo") if the node is gone
  LogInfo(const std::string& name, const BT::NodeConfig& config,
          const BT::RosNodeParams& params);

  // Static method to define the ports
  static BT::PortsList providedPorts();

  // Override the virtual function tick()
  BT::NodeStatus tick() override;

private:
  rclcpp::Logger logger_;

};

} // namespace monkey_bt_util

#endif // MONKEY_BT_UTIL__LOG_INFO_HPP_
