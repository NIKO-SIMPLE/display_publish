#include <QApplication>
#include <QLabel>
#include <QString>
#include "rclcpp/rclcpp.hpp"
#include "status_interfaces/msg/system_status.hpp"
using SystemStatus=status_interfaces::msg::SystemStatus;

class SysStatusDisplay : public rclcpp::Node{
private:
    rclcpp::Subscription<SystemStatus>::SharedPtr subscription_;
    QLabel *label_;
public:
    SysStatusDisplay():Node("sys_status_display"){
        subscription_=this->create_subscription<SystemStatus>("system_status_pub",10,
            [&](const SystemStatus::SharedPtr msg)->void{
                label_->setText(get_qst_from_msg(msg));
            }
        );
        label_=new QLabel(get_qst_from_msg(std::make_shared<SystemStatus>()));
        label_->show();
    }
    QString get_qst_from_msg(const SystemStatus::SharedPtr msg){
        std::stringstream show_str;
        show_str<<"-----------display---------------\n"
        <<"数据时间\t"<<msg->stamp.sec<<"\ts\n"
        <<"用户名\t"<<msg->host_name<<"\t\n"
        <<"CPU使用率\t"<<msg->cpu_percent<<"\t%\n"
        <<"内存使用率\t"<<msg->memory_percent<<"\ts\n"
        <<"内存大小\t"<<msg->memory_total<<"\ts\n"
        <<"可用内存大小\t"<<msg->memory_available<<"\ts\n"
        <<"网络发送量\t"<<msg->net_sent<<"\ts\n"
        <<"网络接收量\t"<<msg->net_recv<<"\ts\n";

        return QString::fromStdString(show_str.str());
    }

};


int main(int argc,char **argv)
{
    rclcpp::init(argc,argv);
    QApplication app(argc,argv);
    auto node=std::make_shared<SysStatusDisplay>();
    std::thread spin_thread([&]()->void{rclcpp::spin(node);});
    spin_thread.detach();
    app.exec();
    rclcpp::shutdown();
    return 0;
}
