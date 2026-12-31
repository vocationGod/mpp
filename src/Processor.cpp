#include "Processor.hpp"
#include "Factory.hpp"

class mpp::Processor::Private
{
    friend class Processor;
private:
    /** 帧率控制 */
    int srcFramerate = -1, dstFramerate = -1;
    /** 运行状态 */
    bool isRunning = false;
    /** 队列容量 */
    int capacity = 0;
};

std::shared_ptr<mpp::Processor> mpp::Processor::generate(int srcFramerate, int dstFramerate, int capacity)
{
    if(capacity < 2) {
        return nullptr;
    }

    return Factory::generate<Processor>("MPP_PROCESSOR_DIR", MPP_STR(MPP_REGISTER_PROCESSOR_MOD), [&](Processor* processor){
        processor->d->capacity      = capacity; 
        processor->d->srcFramerate  = srcFramerate;
        processor->d->dstFramerate  = dstFramerate;
    });
}

mpp::Processor::~Processor()
{
    /** 在派生类中调用stop() */
}

bool mpp::Processor::start()
{
    return (d->isRunning = true);
}

bool mpp::Processor::stop()
{
    return !(d->isRunning = false);
}

int mpp::Processor::capacity() const
{
    return d->capacity;
}

bool mpp::Processor::isRunning() const
{
    return d->isRunning;
}

int mpp::Processor::srcFramerate() const
{
    return d->srcFramerate;
}

int mpp::Processor::dstFramerate() const
{
    return d->dstFramerate;
}

void mpp::Processor::setRunning(bool isRunning)
{
    d->isRunning = isRunning;
}

mpp::Processor::Processor()
    : d(std::unique_ptr<Private>(new Private()))
{
}
