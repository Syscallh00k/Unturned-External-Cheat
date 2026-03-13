#ifndef UNTURNED_THREAD_H
#define UNTURNED_THREAD_H

#include "../entry/entry.h"

namespace unturned {
    namespace threads {
        struct ManagedThread {
            HANDLE handle = nullptr;
            std::atomic<bool> running{false};

            auto Start(std::function<void(std::atomic<bool> &)> fn) -> bool {
                if (running.load()) return true;

                auto *ctx = new std::function<void(std::atomic<bool> &)>(std::move(fn));

                handle = CreateThread(0, 0, [](LPVOID param) -> DWORD {
                    auto *fn_ptr = static_cast<std::function<void(std::atomic<bool> &)> *>(param);
                    std::atomic<bool> alive{true};
                    (*fn_ptr)(alive);
                    delete fn_ptr;
                    return 0;
                }, ctx, 0, 0);

                if (!handle || handle == INVALID_HANDLE_VALUE) {
                    delete ctx;
                    handle = nullptr;
                    return false;
                }

                running.store(true);
                return true;
            }

            auto Stop() -> void {
                if (!running.load() || !handle) return;
                running.store(false);
                WaitForSingleObject(handle, 2000);
                CloseHandle(handle);
                handle = nullptr;
            }
        };

        ManagedThread instance_thread;
        ManagedThread scheduler_thread;
        ManagedThread misc_thread;
        ManagedThread psilent_thread;
        ManagedThread bullettp_thread;
        ManagedThread player_thread;
        ManagedThread zombie_thread;
        ManagedThread animal_thread;
        ManagedThread item_thread;
        ManagedThread physx_thread;

        auto Initialization() -> bool {
            if (!instance_thread.Start([](std::atomic<bool> &alive) {
                while (alive.load())
                    entry::update::UpdateInstances();
            })) {
                Log::Message(Log::Error, xorstr_("Failed To Create Instance Thread"));
                return false;
            }
            Log::Message(Log::Thread, xorstr_("Instance Thread Created"));

            if (!scheduler_thread.Start([](std::atomic<bool> &alive) {
                while (alive.load()) {
                    scheduler::Tick();
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
            })) {
                Log::Message(Log::Error, xorstr_("Failed To Create Scheduler Thread"));
                return false;
            }
            Log::Message(Log::Thread, xorstr_("Scheduler Thread Created"));

            return true;
        }

        auto Update() -> void {
            auto manage = [](ManagedThread &t, bool condition,
                             std::function<void(std::atomic<bool> &)> fn,
                             const char *name) {
                if (condition && !t.running.load()) {
                    if (t.Start(std::move(fn)))
                        Log::Message(Log::Thread, xorstr_("Thread Started: %s"), 1, 1, name);
                    else
                        Log::Message(Log::Error, xorstr_("Failed To Start Thread: %s"), 1, 1, name);
                } else if (!condition && t.running.load()) {
                    t.Stop();
                    Log::Message(Log::Thread, xorstr_("Thread Stopped: %s"), 1, 1, name);
                }
            };

            manage(misc_thread, features::misc::do_misc,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) misc::Update();
                   },
                   xorstr_("Misc"));

            manage(psilent_thread, features::aimbot::psilent,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) entry::psilent::PSilent();
                   },
                   xorstr_("PSilent"));

            manage(bullettp_thread, features::aimbot::bullet_tp,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) entry::bullettp::BulletTP();
                   },
                   xorstr_("BulletTP"));

            manage(zombie_thread, features::visuals::zombies::draw_zombies,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) entry::update::UpdateZombies();
                   },
                   xorstr_("Zombie"));

            manage(player_thread, features::visuals::players::draw_players,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) entry::update::UpdatePlayers();
                   },
                   xorstr_("Players"));

            manage(animal_thread, features::visuals::animals::draw_animals,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) entry::update::UpdateAnimals();
                   },
                   xorstr_("Animals"));

            manage(item_thread, features::visuals::items::draw_items,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) entry::update::UpdateItems();
                   },
                   xorstr_("Items"));

            manage(physx_thread, 1,
                   [](std::atomic<bool> &alive) {
                       while (alive.load()) {
                           sdk::physx::CacheActors(false);
                           std::this_thread::sleep_for(std::chrono::milliseconds(100));
                       }
                   },
                   xorstr_("PhysX"));
        }

        auto Shutdown() -> void {
            scheduler_thread.Stop();
            instance_thread.Stop();
            misc_thread.Stop();
            psilent_thread.Stop();
            bullettp_thread.Stop();
            Log::Message(Log::Thread, xorstr_("All Threads Stopped"));
        }
    }
}
#endif //UNTURNED_THREAD_H
