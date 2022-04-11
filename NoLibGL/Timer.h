#pragma once

#define WINDOWS_32_MEAN_AND_LEAN
#include <profileapi.h>

struct Timer
{
	float dt;
    double prev;
    unsigned long long frequency;
    unsigned long long startoffset;
};

void 
init_timer(Timer& timer)
{
    QueryPerformanceFrequency((LARGE_INTEGER*)&timer.frequency);
    QueryPerformanceCounter((LARGE_INTEGER*)&timer.startoffset);
    timer.dt = 0.0f;
    timer.prev = 0.0;
}

void
update_timer(Timer& timer)
{
    unsigned long long value;
    QueryPerformanceCounter((LARGE_INTEGER*)&value);
    double curr = (double)(value - timer.startoffset) / (double)timer.frequency;

    timer.dt = curr - timer.prev;
    timer.prev = curr;
}
