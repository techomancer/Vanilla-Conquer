#include "framelimit.h"
#include "wwmouse.h"
#include "settings.h"
#if defined(__sgi)
#include <sys/time.h>
#include <unistd.h>
#else
#include <chrono>
#endif

#ifdef _WIN32
#include <windows.h>
#endif

#include "mssleep.h"

extern WWMouseClass* WWMouse;

#ifdef NEW_VIDEO_BUILD
void Video_Render_Frame();
#endif

void Frame_Limiter(FrameLimitFlags flags)
{
#if defined(__sgi)
    static struct timeval frame_start;
    static bool initialized = false;
    if (!initialized) {
        gettimeofday(&frame_start, NULL);
        initialized = true;
    }

#ifdef NEW_VIDEO_BUILD
    static long render_avg = 0;

    struct timeval render_start;
    gettimeofday(&render_start, NULL);
    long render_remaining = (frame_start.tv_sec - render_start.tv_sec) * 1000 + (frame_start.tv_usec - render_start.tv_usec) / 1000;

    if (!(flags & FL_FORCE_RENDER) && render_remaining > render_avg) {
        if (!(flags & FL_NO_BLOCK)) {
            ms_sleep(unsigned(render_remaining));
        } else {
            ms_sleep(1); // Unconditionally yield for minimum time.
        }
        return;
    }

    Video_Render_Frame();

    struct timeval render_end;
    gettimeofday(&render_end, NULL);
    long render_time = (render_end.tv_sec - render_start.tv_sec) * 1000 + (render_end.tv_usec - render_start.tv_usec) / 1000;

    // keep up some average so we have an idea if we need to skip a frame or not
    render_avg = (render_avg + render_time) / 2;
#endif

    if (Settings.Video.FrameLimit > 0 && !(flags & FL_NO_BLOCK)) {
#ifdef NEW_VIDEO_BUILD
        struct timeval frame_end = render_end;
#else
        struct timeval frame_end;
        gettimeofday(&frame_end, NULL);
#endif
        unsigned int min_frame_time = 1000000 / Settings.Video.FrameLimit;
        long cur_frame_time = (frame_end.tv_sec - frame_start.tv_sec) * 1000000 + (frame_end.tv_usec - frame_start.tv_usec);
        if (cur_frame_time < min_frame_time) {
            frame_start.tv_usec += min_frame_time;
            while (frame_start.tv_usec >= 1000000) {
                frame_start.tv_usec -= 1000000;
                frame_start.tv_sec++;
            }
            us_sleep(min_frame_time - cur_frame_time);
        } else {
            frame_start = frame_end;
        }
    }
#else
    static auto frame_start = std::chrono::steady_clock::now();
#ifdef NEW_VIDEO_BUILD
    static auto render_avg = 0;

    auto render_start = std::chrono::steady_clock::now();
    auto render_remaining = std::chrono::duration_cast<std::chrono::milliseconds>(frame_start - render_start).count();

    if (!(flags & FL_FORCE_RENDER) && render_remaining > render_avg) {
        if (!(flags & FL_NO_BLOCK)) {
            ms_sleep(unsigned(render_remaining));
        } else {
            ms_sleep(1); // Unconditionally yield for minimum time.
        }
        return;
    }

    Video_Render_Frame();

    auto render_end = std::chrono::steady_clock::now();
    auto render_time = std::chrono::duration_cast<std::chrono::milliseconds>(render_end - render_start).count();

    // keep up some average so we have an idea if we need to skip a frame or not
    render_avg = (render_avg + render_time) / 2;
#endif

    if (Settings.Video.FrameLimit > 0 && !(flags & FL_NO_BLOCK)) {
#ifdef NEW_VIDEO_BUILD
        auto frame_end = render_end;
#else
        auto frame_end = std::chrono::steady_clock::now();
#endif
        unsigned int min_frame_time = 1000000 / Settings.Video.FrameLimit;
        auto cur_frame_time = std::chrono::duration_cast<std::chrono::microseconds>(frame_end - frame_start).count();
        if (cur_frame_time < min_frame_time) {
            frame_start += std::chrono::microseconds{min_frame_time};
            us_sleep(min_frame_time - cur_frame_time);
        } else {
            frame_start = frame_end;
        }
    }
#endif
}
