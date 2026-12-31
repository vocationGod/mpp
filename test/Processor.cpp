#include <iostream>
#include <csignal>

#include "mpp/ctrls/Resolution.hpp"

#include "mpp/Processor.hpp"
#include "mpp/Camera.hpp"
#include "mpp/Frame.hpp"

#ifdef MPP_LINUX_OS
#include <poll.h>
#endif

/**  */
static bool stop = false;
void sighandler(int sig)
{
    stop = (sig == SIGINT);
}

int main(int argc, char* argv[])
{
    std::signal(SIGINT, sighandler);

    /** 创建输入设备节点 */
    auto camera = mpp::Camera::generate("/dev/video11", 1920, 1080, mpp::Format::YUV420SP);
    if(!camera || !camera->start()) {
        return -1;
    }

    /** 创建VPSS设备节点 */
    auto processor = mpp::Processor::generate();
    if(!processor || !processor->start()) {
        return -2;
    }

    /** 获取输入设备输出端口 */
    if(!camera->out() || !camera->out()->resume()) {
        return -3;
    }

    /** 获取VPSS设备输入端口 */
    if(!processor->in() || !processor->in()->resume()) {
        return -4;
    }

    /** 获取VPSS设备输出端口(此处模拟用2号输出端口) */
    int id = 2;
    if(!processor->out(id) || !processor->out(id)->resume()) {
        return -5;
    }

    /** 查询2号端口是否支持输出分辨率与格式配置 */
    auto ctrl = processor->out(id)->query<mpp::Resolution>();
    if(ctrl) {
        ctrl->setResolution(640, 512, mpp::Format::RGB888);
    }

#ifdef MPP_WIN_OS
    /** 相机线程 */
    std::thread cameraThread([&](){
        while(!stop) {
            auto frame = camera->out()->acquire(100);
            if(!frame || frame->empty()) {
                continue;
            }

            if(!processor->in()->submit(frame)) {
                std::cout << "processor submit error\n";
            }
        }
    });

    /** VPSS线程 */
    int count = 0;
    std::thread processorThread([&](){
        while(!stop) {
            auto frame = processor->out(id)->acquire();
                if(!frame || frame->empty()) {
                    continue;
                }

                ++count;

                /** 打印输出 */
                std::cout << "[" << count << "] " << frame->width() << "x" << frame->height() << "@" << mpp::toString(frame->format()) << "-" << frame->handle() << "\n";
        }
    });

    if(cameraThread.joinable()) {
        cameraThread.join();
    }
    
    if(processorThread.joinable()) {
        processorThread.join();
    }
#else
    if(camera->out()->descriptor() < 0 || processor->out(id)->descriptor() < 0) {
        return -6;
    }

    std::vector<pollfd> fdList;
    fdList.push_back(pollfd{.fd = camera->out()->descriptor(), .events = POLLIN, .revents = 0});
    fdList.push_back(pollfd{.fd = processor->out(id)->descriptor(), .events = POLLIN, .revents = 0});

    int count = 0;
    while(!stop) {
        auto retval = poll(fdList.data(), fdList.size(), 100);
        if(retval <= 0) {
            continue;
        }

        for(auto fd : fdList) {
            if(!(fd.revents & POLLIN)) {
                continue;
            }

            if(fd.fd == camera->out()->descriptor()) {
                auto frame = camera->out()->acquire();
                if(!frame || frame->empty()) {
                    continue;
                }

                if(!processor->in()->submit(frame)) {
                    std::cerr << "processor submit error\n";
                }

            }else if(fd.fd == processor->out(id)->descriptor()) {
                auto frame = processor->out(id)->acquire();
                if(!frame || frame->empty()) {
                    continue;
                }

                ++count;

                /** 打印输出 */
                std::cout << "[" << count << "] " << frame->width() << "x" << frame->height() << "@" << mpp::toString(frame->format()) << "-" << frame->handle() << "\n";
            }
        }
    }
#endif
    return 0;
}