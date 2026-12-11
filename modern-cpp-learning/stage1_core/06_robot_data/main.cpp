
#include <iostream>
#include <memory>
#include <vector>
#include <string>

struct SensorData
{
    int frame_id = 0;
    std::vector<float> ranges;

    SensorData(int id) : frame_id(id)
    {
        std::cout << "创建传感器数据: "
                  << frame_id << '\n';
    }

    ~SensorData()
    {
        std::cout << "销毁传感器数据: "
                  << frame_id << '\n';
    }
};

class SensorModule
{
public:
    std::shared_ptr<SensorData> publish(int id)
    {
        auto data = std::make_shared<SensorData>(id);

        data->ranges = {1.2f, 2.5f, 3.6f, 4.8f};

        std::cout << "传感器产生数据\n";

        return data;
    }
};

// 感知模块
class PerceptionModule
{
public:
    void process(std::shared_ptr<const SensorData> data)
    {
        if (!data)
            return;

        std::cout << "\n感知模块处理数据\n";

        std::cout << "Frame ID: "
                  << data->frame_id << '\n';

        std::cout << "数据数量: "
                  << data->ranges.size() << '\n';

        std::cout << "强引用计数: "
                  << data.use_count() << '\n';
    }
};

// 监控模块
class MonitorModule
{
public:
    void observe(const std::shared_ptr<SensorData>& data)
    {
        data_ = data;
    }

    void check()
    {
        auto data = data_.lock();

        if (data)
        {
            std::cout << "\n监控模块：数据仍然存在\n";

            std::cout << "Frame ID: "
                      << data->frame_id << '\n';
        }
        else
        {
            std::cout << "\n监控模块：数据已经销毁\n";
        }
    }

private:
    std::weak_ptr<SensorData> data_;
};

int main()
{
    SensorModule sensor;
    PerceptionModule perception;
    MonitorModule monitor;

    std::cout << "------ 产生数据 ------\n";

    auto data = sensor.publish(100);

    std::cout << "当前引用计数: "
              << data.use_count() << '\n';

    std::cout << "\n------ 模块接收数据 ------\n";

    monitor.observe(data);

    perception.process(data);

    std::cout << "\n当前引用计数: "
              << data.use_count() << '\n';

    std::cout << "\n------ 释放数据 ------\n";

    data.reset();

    monitor.check();

    std::cout << "\n------ 程序结束 ------\n";

    return 0;
}
