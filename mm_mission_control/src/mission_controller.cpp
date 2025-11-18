// #include <rclcpp/rclcpp.hpp>
// #include "nav2_msgs/action/navigate_to_pose.hpp"
// #include "rclcpp_action/rclcpp_action.hpp"
// #include "std_srvs/srv/trigger.hpp"

// enum class State {
//     IDLE,
//     NAV_PICK,
//     PICK,
//     NAV_PLACE,
//     PLACE,
//     DONE,
//     ERROR,
//     E_STOP
// };

// class MissionController : public rclcpp::Node {
// public:
//     MissionController() : Node("mission_controller"), state_(State::IDLE) {
//         timer_ = this->create_wall_timer(
//             200ms, std::bind(&MissionController::run, this));

//         nav_client_ = rclcpp_action::create_client<nav2_msgs::action::NavigateToPose>(
//             this, "navigate_to_pose");

//         pick_client_ = this->create_client<std_srvs::srv::Trigger>("pick_object");
//         place_client_ = this->create_client<std_srvs::srv::Trigger>("place_object");

//         e_stop_sub_ = this->create_subscription<std_msgs::msg::Bool>(
//             "estop", 1, std::bind(&MissionController::estopCallback, this, _1));
//     }

// private:
//     void run() {
//         switch(state_) {

//         case State::IDLE:
//             RCLCPP_INFO(get_logger(), "Mission started");
//             state_ = State::NAV_PICK;
//             break;

//         case State::NAV_PICK:
//             if (navigate(pick_pose_)) state_ = State::PICK;
//             break;

//         case State::PICK:
//             if (trigger(pick_client_))
//                 state_ = State::NAV_PLACE;
//             else
//                 state_ = State::ERROR;
//             break;

//         case State::NAV_PLACE:
//             if (navigate(place_pose_)) state_ = State::PLACE;
//             break;

//         case State::PLACE:
//             if (trigger(place_client_))
//                 state_ = State::DONE;
//             else
//                 state_ = State::ERROR;
//             break;

//         case State::ERROR:
//             RCLCPP_WARN(get_logger(),"Recovering...");
//             recover();
//             break;

//         case State::E_STOP:
//             RCLCPP_ERROR(get_logger(),"EMERGENCY STOP!");
//             return;

//         case State::DONE:
//             RCLCPP_INFO(get_logger(),"Task completed.");
//             state_ = State::IDLE;
//             break;
//         }
//     }

//     bool navigate(geometry_msgs::msg::PoseStamped pose);
//     bool trigger(rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr client);
//     void recover();
//     void estopCallback(const std_msgs::msg::Bool::SharedPtr msg);

//     State state_;
//     rclcpp::TimerBase::SharedPtr timer_;
//     rclcpp_action::Client<nav2_msgs::action::NavigateToPose>::SharedPtr nav_client_;
//     rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr pick_client_, place_client_;
//     rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr e_stop_sub_;
//     geometry_msgs::msg::PoseStamped pick_pose_, place_pose_;
// };



#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <std_msgs/msg/bool.hpp>
#include <nav2_msgs/action/navigate_to_pose.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <chrono>

using namespace std::chrono_literals;
using NavigateToPose = nav2_msgs::action::NavigateToPose;

class MissionController : public rclcpp::Node {
public:
  MissionController(): Node("mission_controller") {
    nav_client_ = rclcpp_action::create_client<NavigateToPose>(this, "navigate_to_pose");
    pick_client_ = this->create_client<std_srvs::srv::Trigger>("pick_object");
    place_client_ = this->create_client<std_srvs::srv::Trigger>("place_object");
    estop_sub_ = this->create_subscription<std_msgs::msg::Bool>("estop", 10, std::bind(&MissionController::estop_cb, this, std::placeholders::_1));
    timer_ = this->create_wall_timer(500ms, std::bind(&MissionController::tick, this));
    RCLCPP_INFO(this->get_logger(), "MissionController started");

    // default example poses - change to real map coordinates
    pick_pose_.header.frame_id = "map";
    pick_pose_.pose.position.x = 1.0;
    pick_pose_.pose.position.y = 0.0;
    pick_pose_.pose.orientation.w = 1.0;

    place_pose_.header.frame_id = "map";
    place_pose_.pose.position.x = 0.0;
    place_pose_.pose.position.y = -1.0;
    place_pose_.pose.orientation.w = 1.0;
  }

private:
  enum class State { IDLE, NAV_PICK, PICK, NAV_PLACE, PLACE, DONE, ERROR, E_STOP } state_ = State::IDLE;

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr estop_sub_;

  rclcpp_action::Client<NavigateToPose>::SharedPtr nav_client_;
  rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr pick_client_, place_client_;

  geometry_msgs::msg::PoseStamped pick_pose_, place_pose_;

  bool estop_{false};

  void estop_cb(const std_msgs::msg::Bool::SharedPtr msg) {
    estop_ = msg->data;
    if (estop_) {
      state_ = State::E_STOP;
      RCLCPP_ERROR(get_logger(), "E-STOP received");
    }
  }

  void tick() {
    switch(state_) {
      case State::IDLE:
        RCLCPP_INFO(get_logger(), "State: IDLE -> start NAV_PICK");
        state_ = State::NAV_PICK;
        break;

      case State::NAV_PICK:
        RCLCPP_INFO(get_logger(), "Navigating to pick pose...");
        if (navigate_to(pick_pose_)) state_ = State::PICK;
        else state_ = State::ERROR;
        break;

      case State::PICK:
        RCLCPP_INFO(get_logger(), "Calling pick service...");
        if (call_trigger(pick_client_)) state_ = State::NAV_PLACE;
        else state_ = State::ERROR;
        break;

      case State::NAV_PLACE:
        RCLCPP_INFO(get_logger(), "Navigating to place pose...");
        if (navigate_to(place_pose_)) state_ = State::PLACE;
        else state_ = State::ERROR;
        break;

      case State::PLACE:
        RCLCPP_INFO(get_logger(), "Calling place service...");
        if (call_trigger(place_client_)) state_ = State::DONE;
        else state_ = State::ERROR;
        break;

      case State::DONE:
        RCLCPP_INFO(get_logger(), "Mission completed. Returning to IDLE.");
        state_ = State::IDLE;
        break;

      case State::ERROR:
        RCLCPP_WARN(get_logger(), "Entered ERROR state. Attempting recovery.");
        // simple recovery: wait and retry once then abort
        rclcpp::sleep_for(1s);
        state_ = State::IDLE;
        break;

      case State::E_STOP:
        RCLCPP_ERROR(get_logger(), "E-STOP active — halting operations.");
        // do not change state until estop cleared
        break;
    }
  }

  bool navigate_to(const geometry_msgs::msg::PoseStamped &goal_pose) {
    if (!nav_client_->wait_for_action_server(2s)) {
      RCLCPP_WARN(get_logger(), "Navigate action server not available");
      return false;
    }
    auto goal_msg = NavigateToPose::Goal();
    goal_msg.pose = goal_pose;

    auto send_goal_options = rclcpp_action::Client<NavigateToPose>::SendGoalOptions();

    auto future = nav_client_->async_send_goal(goal_msg, send_goal_options);
    // Wait for result synchronously for simplicity; for better behavior use callbacks
    auto status = rclcpp::spin_until_future_complete(this->get_node_base_interface(), future, 30s);
    if (status != rclcpp::FutureReturnCode::SUCCESS) {
      RCLCPP_WARN(get_logger(), "Failed to send navigation goal");
      return false;
    }
    auto goal_handle = future.get();
    if (!goal_handle) {
      RCLCPP_WARN(get_logger(), "Goal was rejected by server");
      return false;
    }

    auto result_future = nav_client_->async_get_result(goal_handle);
    auto rstatus = rclcpp::spin_until_future_complete(this->get_node_base_interface(), result_future, 60s);
    if (rstatus != rclcpp::FutureReturnCode::SUCCESS) {
      RCLCPP_WARN(get_logger(), "Failed to get navigation result");
      return false;
    }
    auto result = result_future.get();
    if (result.code == rclcpp_action::ResultCode::SUCCEEDED) {
      RCLCPP_INFO(get_logger(), "Navigation SUCCEEDED");
      return true;
    } else {
      RCLCPP_WARN(get_logger(), "Navigation failed");
      return false;
    }
  }

  bool call_trigger(rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr client) {
    if (!client->wait_for_service(2s)) {
      RCLCPP_WARN(get_logger(), "Service not available");
      return false;
    }
    auto req = std::make_shared<std_srvs::srv::Trigger::Request>();
    auto future = client->async_send_request(req);
    auto status = rclcpp::spin_until_future_complete(this->get_node_base_interface(), future, 10s);
    if (status != rclcpp::FutureReturnCode::SUCCESS) {
      RCLCPP_WARN(get_logger(), "Service call failed");
      return false;
    }
    auto res = future.get();
    return res->success;
  }
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<MissionController>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}

