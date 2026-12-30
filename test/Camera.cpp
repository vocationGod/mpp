#include <iostream>
#include <csignal>

#include "mpp/ctrls/Freeze.hpp"
#include "mpp/ctrls/Flip.hpp"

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

        /** 如果支持翻转则间隔500帧进行一次水平翻转 */
        if(count % 500 == 0) {
            auto ctrl = endpoint->query<mpp::Flip>();
            if(ctrl) {
                ctrl->setFlip(mpp::Flip::Horizontal);
            }
        }

        /** 如果支持翻转则间隔1000帧进行一次垂直翻转 */
        if(count % 1000 == 0) {
            auto ctrl = endpoint->query<mpp::Flip>();
            if(ctrl) {
                ctrl->setFlip(mpp::Flip::Vertial);
            }
        }

        /** 如果支持翻转则间隔1500帧进行一次水平、垂直翻转 */
        if(count % 1500 == 0) {
            auto ctrl = endpoint->query<mpp::Flip>();
            if(ctrl) {
                ctrl->setFlip(mpp::Flip::Horizontal | mpp::Flip::Vertial);
            }
        }

        /** 如果支持翻转则间隔2000帧进行一次取消翻转 */
        if(count % 2000 == 0) {
            auto ctrl = endpoint->query<mpp::Flip>();
            if(ctrl) {
                ctrl->setFlip(mpp::Flip::Orientations());
            }
        }

        /** 保存第10帧图片 */
        if(count == 10) {
            static bool saved = false;
            if(!saved) {
                saved = frame->save("test.yuv");

                if(saved) {
                    std::cout << "save success, linesize[" << frame->linesize(0) << "," << frame->linesize(1) << "," << frame->linesize(2) << "]\n";
                }else {
                    std::cout << "save error, linesize[" << frame->linesize(0) << "," << frame->linesize(1) << "," << frame->linesize(2) << "]\n";
                }
            }
        }

        /** 打印输出 */
        std::cout << "[" << count << "] " << frame->width() << "x" << frame->height() << "@" << mpp::toString(frame->format()) << "-" << frame->handle() << "\n";
    }

    return 0;
}