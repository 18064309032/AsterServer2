#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

#include "asterevent.h"

class TestEvent final : public AsterEvent
{
public:
    /**
     * @brief 创建仅包含基类信息的测试事件。
     */
    TestEvent() noexcept
        : AsterEvent(Aster::EventType::MdConnected)
    {
    }

public:
    /**
     * @brief 在工作线程中批量生成事件并记录编号。
     *
     * @param ids 当前线程独占的编号缓冲区。
     */
    static void generateIds(std::vector<std::uint64_t>& ids)
    {
        for (std::uint64_t& id : ids)
        {
            id = TestEvent().id();
        }
    }
};

static_assert(!std::is_constructible_v<AsterEvent>);
static_assert(!std::is_destructible_v<AsterEvent>);
static_assert(!std::is_assignable_v<AsterEvent&, const AsterEvent&>);

/**
 * @brief 验证事件身份、时间、超时边界和跨线程编号。
 *
 * @return 全部通过返回零，否则输出失败原因并返回一。
 */
int main()
{
    const std::int64_t before = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    const TestEvent first;
    const std::int64_t after = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    if (first.id() == 0 || first.timestamp() < before || first.timestamp() > after ||
        first.dateTime().toMSecsSinceEpoch() != first.timestamp() / 1000)
    {
        std::cerr << "事件编号、微秒时间戳或本地时间转换错误\n";
        return 1;
    }

    if (!first.hasExpired(std::chrono::milliseconds(0)) ||
        !first.hasExpired(std::chrono::milliseconds(-1)) ||
        first.hasExpired((std::chrono::milliseconds::max)()))
    {
        std::cerr << "超时边界判断错误\n";
        return 1;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(5));
    const TestEvent second;
    if (first == second || first.usecsTo(second) < 5000 ||
        first.msecsTo(second) != first.usecsTo(second) / 1000 ||
        second.usecsTo(first) != -first.usecsTo(second) ||
        second.msecsTo(first) != -first.msecsTo(second) ||
        first.elapsed() < first.msecsTo(second) || first.elapsedMicroseconds() < first.usecsTo(second) ||
        !first.hasExpired(std::chrono::milliseconds(5)))
    {
        std::cerr << "事件时间差、经过时间或超时判断错误\n";
        return 1;
    }

    TestEvent copy(first);
    TestEvent moved(std::move(copy));
    TestEvent assigned;
    assigned = first;
    TestEvent transferred;
    transferred = std::move(assigned);
    if (moved.type() != first.type() || transferred.type() != first.type() ||
        moved != first || transferred != first || moved.id() != first.id() ||
        transferred.id() != first.id() || moved.timestamp() != first.timestamp() ||
        transferred.timestamp() != first.timestamp() || moved.usecsTo(first) != 0 ||
        transferred.usecsTo(first) != 0)
    {
        std::cerr << "复制或移动后丢失原事件身份或创建时间\n";
        return 1;
    }

    std::vector<std::thread> threads;
    std::vector<std::vector<std::uint64_t>> batches(4, std::vector<std::uint64_t>(1000));
    for (std::vector<std::uint64_t>& batch : batches)
    {
        threads.emplace_back(&TestEvent::generateIds, std::ref(batch));
    }

    for (std::thread& thread : threads)
    {
        thread.join();
    }

    std::vector<std::uint64_t> ids;
    for (const std::vector<std::uint64_t>& batch : batches)
    {
        ids.insert(ids.end(), batch.begin(), batch.end());
    }
    std::sort(ids.begin(), ids.end());
    if (ids.size() != 4000 || std::adjacent_find(ids.begin(), ids.end()) != ids.end())
    {
        std::cerr << "并发创建的事件编号重复或数量错误\n";
        return 1;
    }
    return 0;
}
