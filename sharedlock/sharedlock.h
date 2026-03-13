#ifndef UNTURNED_SHAREDLOCK_H
#define UNTURNED_SHAREDLOCK_H

namespace unturned {
    class SRWSharedLockGuard {
    public:
        explicit SRWSharedLockGuard(PSRWLOCK lock) : m_lock(lock) {
            AcquireSRWLockShared(m_lock);
        }

        ~SRWSharedLockGuard() {
            ReleaseSRWLockShared(m_lock);
        }

        SRWSharedLockGuard(const SRWSharedLockGuard &) = delete;

        SRWSharedLockGuard &operator=(const SRWSharedLockGuard &) = delete;

        SRWSharedLockGuard(SRWSharedLockGuard &&) = delete;

        SRWSharedLockGuard &operator=(SRWSharedLockGuard &&) = delete;

    private:
        PSRWLOCK m_lock;
    };

    class SRWExclusiveLockGuard {
    public:
        explicit SRWExclusiveLockGuard(PSRWLOCK lock) : m_lock(lock) {
            AcquireSRWLockExclusive(m_lock);
        }

        ~SRWExclusiveLockGuard() {
            ReleaseSRWLockExclusive(m_lock);
        }

        SRWExclusiveLockGuard(const SRWExclusiveLockGuard &) = delete;

        SRWExclusiveLockGuard &operator=(const SRWExclusiveLockGuard &) = delete;

        SRWExclusiveLockGuard(SRWExclusiveLockGuard &&) = delete;

        SRWExclusiveLockGuard &operator=(SRWExclusiveLockGuard &&) = delete;

    private:
        PSRWLOCK m_lock;
    };
}
#endif //UNTURNED_SHAREDLOCK_H
