#include <rclcpp/rclcpp.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <chrono>

using namespace std::chrono_literals;

class PickPlaceServer : public rclcpp::Node {
public:
  PickPlaceServer(): Node("pick_place_server") {
    pick_ = this->create_service<std_srvs::srv::Trigger>(
      "pick_object", std::bind(&PickPlaceServer::pick_cb, this, std::placeholders::_1, std::placeholders::_2));
    place_ = this->create_service<std_srvs::srv::Trigger>(
      "place_object", std::bind(&PickPlaceServer::place_cb, this, std::placeholders::_1, std::placeholders::_2));
    RCLCPP_INFO(this->get_logger(), "PickPlace mock server ready");
  }

private:
  void pick_cb(const std::shared_ptr<std_srvs::srv::Trigger::Request> req,
               std::shared_ptr<std_srvs::srv::Trigger::Response> res) {
    (void)req;
    RCLCPP_INFO(this->get_logger(), "Pick requested — simulating gripper close...");
    rclcpp::sleep_for(1s);
    res->success = true;
    res->message = "pick simulated OK";
  }

  void place_cb(const std::shared_ptr<std_srvs::srv::Trigger::Request> req,
               std::shared_ptr<std_srvs::srv::Trigger::Response> res) {
    (void)req;
    RCLCPP_INFO(this->get_logger(), "Place requested — simulating gripper open...");
    rclcpp::sleep_for(1s);
    res->success = true;
    res->message = "place simulated OK";
  }

  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr pick_, place_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PickPlaceServer>());
  rclcpp::shutdown();
  return 0;
}
