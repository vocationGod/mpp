#include <iostream>
#include <csignal>

#include "mpp/ctrls/Freeze.hpp"
#include "mpp/Camera.hpp"
#include "mpp/Frame.hpp"

/** 从前端输入取图，如果支持冻结功能则每取1000帧翻转冻结一次前端输入设备 */
static bool stop = false;
void sighandler(int sig)
{
    stop = (sig == SIGINT);
}

int main(int argc, char* argv[])
{
    std::signal(SIGINT, sighandler);

    /** 创建设备节点 */
    auto camera = mpp::Camera::generate("/dev/video11", 1920, 1080, mpp::Format::YUV420SP);
    if(!camera || !camera->start()) {
        return -1;
    }

    /** 获取输出端口 */
    auto endpoint = camera->out();
    if(!endpoint || !endpoint->resume()) {
        return -2;
    }

    int count = 0;
    while(!stop) {
        /** 从设备端口取图 */
        auto frame = endpoint->acquire();
        if(!frame || frame->empty()) {
            continue;
        }

        /** 如果支持冻结功能则每取1000帧翻转冻结一次前端输入设备 */
        ++count;
        if(count % 1000 == 0) {
            auto ctrl = endpoint->query<mpp::Freeze>();
            if(ctrl) {
                ctrl->setFrozen(!ctrl->isFrozen());
            }
        }

        /** 打印输出 */
        std::cout << "[" << count << "] " << frame->width() << "x" << frame->height() << "@" << mpp::toString(frame->format()) << "-" << frame->handle() << "\n";
    }

    return 0;
}