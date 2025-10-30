#include <QApplication>
#include <QLabel>
#include <QString>
#include <status_interfaces/msg/system_status.hpp>
#include <rclcpp/rclcpp.hpp>

using SystemStatus = status_interfaces::msg::SystemStatus;

class SysStatusDisplay : public rclcpp::Node
{
private:
    rclcpp::Subscription<SystemStatus>::SharedPtr my_subscriber;
    std::shared_ptr<QLabel> my_label;

public:
    SysStatusDisplay(/* args */) : Node("system_status_display")
    {
        my_label = std::make_shared<QLabel>();
        my_subscriber = this->create_subscription<SystemStatus>("sys_status", 10, [&](const SystemStatus::SharedPtr msg) -> void
                                                                { my_label->setText(get_qstr_from_msg(msg)); });
        my_label->setText(get_qstr_from_msg(std::make_shared<SystemStatus>()));
        my_label->show();
    }

    /*
    # 每1s获取一次系统状态
        # 消息类型builtin_interfaces/msg/Time 当该接口类型依赖其他功能包的接口时，中间msg不用
        # builtin_interfaces/Time stamp   # 记录时间戳
        # string host_name                # 主机名字
        # float32 cpu_percent             # CPU使用率
        # float32 memory_percent          # 内存使用率
        # float32 memory_total            # 内存总大小
        # float32 memory_available        # 剩余内存
        # float64 net_sent                # 网络发送数据总量 MB
        # float64 net_recv                # 网络数据接受总量 1MB=8Mb
    */

    QString get_qstr_from_msg(const SystemStatus::SharedPtr msg)
    {
        std::stringstream show_string;
        show_string << "***************系统状态***************\n"
                    << "系 统 时 间：" << msg->stamp.sec << "\ts\n"
                    << "主 机 名 字：" << msg->host_name << "\t\n"
                    << "CPU使用率：" << msg->cpu_percent << "\t%\n"
                    << "内存使用率：" << msg->memory_percent << "\t%\n"
                    << "内存总大小：" << msg->memory_total << "\tMB\n"
                    << "剩 余 内 存：" << msg->memory_available << "\tMB\n"
                    << "网络发送数据总量：" << msg->net_sent << "\tMB\n"
                    << "网络数据接受总量：" << msg->net_recv << "\tMB\n"
                    << "**************************************\n";
        return QString::fromStdString(show_string.str());
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    rclcpp::init(argc, argv);

    auto node = std::make_shared<SysStatusDisplay>();
    std::thread spin_thread([&]() -> void {
        rclcpp::spin(node);  //阻塞
    });
    spin_thread.detach();

    app.exec(); // 阻塞
    return 0;
}