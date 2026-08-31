#include "rclcpp/rclcpp.hpp" // ROS 2 C++ client library
#include "std_msgs/msg/string.hpp" // Standard message type for strings
 
using namespace std::chrono_literals; // Handles time duration
 
/**
 * @class MinimalCppPublisher
 * @brief Defines a minimal ROS 2 publisher node.
 *
 * This class inherits from rclcpp::Node and demonstrates creating a
 * publisher, publishing messages, and using a timer callback in ROS 2.
 */
class MinimalCppPublisher : public rclcpp::Node
{
public:
    /**
     * @brief Constructs a MinimalCppPublisher node.
     *
     * Sets up a publisher for 'std_msgs::msg::String' messages on
     * the "/cpp_example_topic" topic and initializes a timer to call
     * the timerCallback method.
     */
    MinimalCppPublisher() : Node("minimal_cpp_publisher"), count_(0)
    {
        // Create a publisher object for sending string messages
        // with a queue size of 10.
        publisher_ = create_publisher<std_msgs::msg::String>(
          "/cpp_example_topic", 10);
 
        // Set up a timer to call the timerCallback function
        timer_ = create_wall_timer(500ms,
          std::bind(&MinimalCppPublisher::timerCallback, this));
 
        RCLCPP_INFO(get_logger(), "Publishing at 2 Hz");
    }
 
    /**
     * @brief Timer callback function.
     *
     * This method is called at a fixed interval.
     * It publishes a string message
     * containing "Hello World" followed by a sequence number.
     *
     *  @return void
     */
    void timerCallback()
    {
        // Create a new String message object.
        auto message = std_msgs::msg::String();
        message.data = "Hello World! " +  std::to_string(count_++);
 
        // Publish the message
        publisher_->publish(message);
    }
 
private:
  // Member variables
  size_t count_;  // Keep track of the number of messages published
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr
    publisher_;  // The publisher object
  rclcpp::TimerBase::SharedPtr timer_;  // Timer
};
 
/**
 * @brief Main function.
 *
 * Initializes the ROS 2 system and runs the minimal_cpp_publisher node.
 * It keeps the node alive until it is manually terminated.
 */
int main(int argc, char * argv[])
{
 
  // Initialize ROS 2.
  rclcpp::init(argc, argv);
 
  // Create an instance of the MinimalCppPublisher node and keep it running.
  auto minimal_cpp_publisher_node = std::make_shared<MinimalCppPublisher>();
  rclcpp::spin(minimal_cpp_publisher_node);
 
  // Shutdown ROS 2 upon node termination.
  rclcpp::shutdown();
 
  // End of program.
  return 0;
}

// #include <rclcpp/rclcpp.hpp>
// #include <std_msgs/msg/string.hpp>


// using namespace std::chrono_literals;

// class MinimalCppPublisher : public rclcpp::Node
// {
// public:
//   MinimalCppPublisher() : Node("minimal_cpp_publisher"), count_(0)
//   {
//     publisher_ = create_publisher<std_msgs::msg::String>("cpp_example_topic", 10);
//     timer_ = create_wall_timer(
//       500ms, std::bind(&MinimalCppPublisher::timerCallback, this));

//     RCLCPP_INFO(get_logger(), "Publishing at 2Hz.");

//   }

//   void timerCallback()
//   {
//     auto message = std_msgs::msg::String();
//     message.data = "Hello, world! " + std::to_string(count_++);
//     // RCLCPP_INFO(get_logger(), "Publishing: '%s'", message.data.c_str());
//     publisher_->publish(message);
//   }

// private:
//   size_t count_;
//   rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
//   rclcpp::TimerBase::SharedPtr timer_;
//   // rclcpp::TimerBase::SharedPtr timer_;


// };

// int main(int argc, char * argv[])
// {
//   rclcpp::init(argc, argv);
  
  
  

//   auto minimal_cpp_publisher = std::make_shared<MinimalCppPublisher>();
//   rclcpp::spin(minimal_cpp_publisher);
//   rclcpp::shutdown();

//   return 0; 
// }