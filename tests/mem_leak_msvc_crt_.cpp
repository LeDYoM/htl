#include <catch2/reporters/catch_reporter_event_listener.hpp>
#include <catch2/reporters/catch_reporter_registrars.hpp>

#ifdef _DEBUG
#include <crtdbg.h>
#endif

class MemoryListener : public Catch::EventListenerBase
{
public:
    using Catch::EventListenerBase::EventListenerBase;
    MemoryListener() = delete;

    void testRunStarting(
        Catch::TestRunInfo const&) override
    {
#ifdef _DEBUG
        _CrtMemCheckpoint(&before_);
#endif
    }

    void testRunEnded(
        Catch::TestRunStats const&) override
    {
#ifdef _DEBUG
        _CrtMemState after{};
        _CrtMemState diff{};

        _CrtMemCheckpoint(&after);

        if (_CrtMemDifference(&diff, &before_, &after))
        {
            _CrtMemDumpStatistics(&diff);
            _CrtMemDumpAllObjectsSince(&before_);
        }
#endif
    }

private:
#ifdef _DEBUG
    _CrtMemState before_{};
#endif
};

CATCH_REGISTER_LISTENER(MemoryListener)
