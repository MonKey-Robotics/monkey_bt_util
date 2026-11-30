#include "monkey_bt_util/plugins/action/log_info.hpp"

namespace monkey_bt_util
{

namespace
{
// The host node's logger, or the "LogInfo" logger if the node is gone.
rclcpp::Logger host_logger(const BT::RosNodeParams& params)
{
    if (auto node = params.nh.lock())
    {
        return node->get_logger();
    }
    return rclcpp::get_logger("LogInfo");
}
} // namespace

// Constructor definitions
LogInfo::LogInfo(const std::string& name, const BT::NodeConfig& config)
  : BT::SyncActionNode(name, config),
    logger_(rclcpp::get_logger("LogInfo"))
{ }

LogInfo::LogInfo(const std::string& name, const BT::NodeConfig& config,
                 const BT::RosNodeParams& params)
  : BT::SyncActionNode(name, config),
    logger_(host_logger(params))
{ }

// Define the static method to provide ports
BT::PortsList LogInfo::providedPorts()
{
    // This action has a single input port called "message"
    return { BT::InputPort<std::string>("message") };
}

// Override the tick() method
BT::NodeStatus LogInfo::tick()
{
    BT::Expected<std::string> msg = getInput<std::string>("message");
    // Check if expected is valid. If not, throw its error
    if (!msg)
    {
        throw BT::RuntimeError("missing required input [message]: ",
                                msg.error() );
    }
    // Use the method value() to extract the valid message.
    // Passed as data, never as the format string.
    RCLCPP_INFO(logger_, "%s", msg.value().c_str());
    return BT::NodeStatus::SUCCESS;
}

} // namespace monkey_bt_util

#include "behaviortree_ros2/plugins.hpp"
BT_REGISTER_ROS_NODES(factory, params)
{
    factory.registerNodeType<monkey_bt_util::LogInfo>("LogInfo", params);
}

#include "behaviortree_cpp/bt_factory.h"
BT_REGISTER_NODES(factory)
{
    factory.registerNodeType<monkey_bt_util::LogInfo>("LogInfo");
}
