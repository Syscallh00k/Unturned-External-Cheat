#ifndef UNTURNED_SCHEDULER_H
#define UNTURNED_SCHEDULER_H

namespace unturned {
    namespace scheduler {
        struct Task {
            const char *name;
            std::function<void()> fn;
            uint32_t interval_ms;
            uint32_t priority;
            uint64_t last_run_ms = 0;
        };

        std::atomic<bool> running{false};
        std::thread scheduler_thread;
        std::vector<Task> tasks;

        inline auto NowMs() -> uint64_t {
            using namespace std::chrono;
            return duration_cast<milliseconds>(
                steady_clock::now().time_since_epoch()
            ).count();
        }

        auto Tick() -> void {
            uint64_t now = NowMs();

            std::vector<Task *> due;
            for (auto &task: tasks)
                if ((now - task.last_run_ms) >= task.interval_ms)
                    due.push_back(&task);

            std::sort(due.begin(), due.end(), [](Task *a, Task *b) {
                return a->priority > b->priority;
            });

            for (auto *task: due) {
                task->fn();
                task->last_run_ms = NowMs();
            }
        }

        auto Start() -> void {
            running.store(true);
            scheduler_thread = std::thread([]() {
                while (running.load()) {
                    Tick();
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
            });
        }

        auto Stop() -> void {
            running.store(false);
            if (scheduler_thread.joinable())
                scheduler_thread.join();
        }
    }
}
#endif //UNTURNED_SCHEDULER_H
