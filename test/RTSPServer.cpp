#include <iostream>
#include <csignal>
#include <thread>
#include <vector>

#include "mpp/RTSPServer.hpp"
#include "mpp/Encoder.hpp"
#include "mpp/Camera.hpp"

#include "mpp/Fragment.hpp"
#include "mpp/Frame.hpp"

#ifdef MPP_LINUX_OS
#include <poll.h>
#endif

/** 从前端输入拿图送入编码器 */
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

    /** 创建编码设备节点 */
    auto encoder = mpp::Encoder::generate(camera->width(), camera->height(), camera->format(), mpp::Media::H265);
    if(!encoder || !encoder->start()) {
        return -2;
    }

    /** 创建推流节点 */
    auto server = mpp::RTSPServer::generate(8554, encoder->media());
    if(!server || !server->start()) {
        return -3;
    }

    /** 打开输出设备端口 */
    if(!camera->out() || !camera->out()->resume()) {
        return -4;
    }

    /** 打开编码器输入端口 */
    if(!encoder->in() || !encoder->in()->resume()) {
        return -5;
    }

    /** 打开编码器输出端口 */
    if(!encoder->out() || !encoder->out()->resume()) {
        return -6;
    }

    /** 打开推流器输入端口 */
    if(!server->in("live0") || !server->in("live0")->resume()) {
        return -7;
    }

    if(!server->in("live1") || !server->in("live1")->resume()) {
        return -8;
    }

    if(!server->in("live2") || !server->in("live2")->resume()) {
        return -9;
    }

#ifdef MPP_WIN_OS
    /** 相机线程 */
    std::thread cameraThread([&](){
        while(!stop) {
            auto frame = camera->out()->acquire(100);
            if(!frame || frame->empty()) {
                continue;
            }

            if(!encoder->in()->submit(frame)) {
                std::cout << "encoder submit error\n";
            }
        }
    });

    /** 编码线程 */
    int count = 0;
    std::thread encoderThread([&](){
        bool hasKey = false;
        FILE* fp = fopen("test.h265", "wb");

        while(!stop) {
            auto fragment = encoder->out()->acquire(100);
            if(!fragment || fragment->empty()) {
                continue;
            }

            server->in("live0")->submit(fragment);
            server->in("live1")->submit(fragment);
            server->in("live2")->submit(fragment);

            /** 必须从第一个关键帧保存，否则有些播放器不能正常播放 */
            if(fragment->type() == mpp::Fragment::SPS || fragment->type() == mpp::Fragment::PPS || fragment->type() == mpp::Fragment::IDRSLICE) {
                if(!hasKey) {
                    hasKey = true;
                }
            }

            if(hasKey) {
                fwrite(fragment->bits(), 1, fragment->sizeInBytes(), fp);
            }

            ++count;

            /** 打印输出 */
            std::cout << "[" << count << "] " << fragment->sizeInBytes() << "\n";
        }

        fclose(fp);
    });

    if(cameraThread.joinable()) {
        cameraThread.join();
    }
    
    if(encoderThread.joinable()) {
        encoderThread.join();
    }
#else 
    if(camera->out()->descriptor() < 0 || encoder->out()->descriptor() < 0) {
        return -10;
    }

    std::vector<pollfd> fdList;
    fdList.push_back(pollfd{.fd = camera->out()->descriptor(), .events = POLLIN, .revents = 0});
    fdList.push_back(pollfd{.fd = encoder->out()->descriptor(), .events = POLLIN, .revents = 0});

    int count = 0;
    bool hasKey = false;
    FILE* fp = fopen("test.h265", "wb");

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
                auto frame = camera->out()->acquire(100);
                if(!frame || frame->empty()) {
                    continue;
                }

                if(!encoder->in()->submit(frame)) {
                    std::cout << "encoder submit error\n";
                }

            }else if(fd.fd == encoder->out()->descriptor()) {
                auto fragment = encoder->out()->acquire(100);
                if(!fragment || fragment->empty()) {
                    continue;
                }

                server->in("live0")->submit(fragment);
                server->in("live1")->submit(fragment);
                server->in("live2")->submit(fragment);

                /** 必须从第一个关键帧保存，否则有些播放器不能正常播放 */
                if(fragment->type() == mpp::Fragment::SPS || fragment->type() == mpp::Fragment::PPS || fragment->type() == mpp::Fragment::IDRSLICE) {
                    if(!hasKey) {
                        hasKey = true;
                    }
                }

                if(hasKey) {
                    fwrite(fragment->bits(), 1, fragment->sizeInBytes(), fp);
                }

                ++count;

                /** 打印输出 */
                std::cout << "[" << count << "] " << fragment->sizeInBytes() << "\n";
            }

        }
    }
    
    fclose(fp);
#endif

    return 0;
}