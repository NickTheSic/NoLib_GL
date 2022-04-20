#pragma once

#define WINDOWS_32_MEAN_AND_LEAN
#include <profileapi.h>

struct Timer
{
    Timer();
	float delta;
    float time;
    unsigned long long frequency;
    unsigned long long startoffset;
};

Timer::Timer()
{
    QueryPerformanceFrequency((LARGE_INTEGER*) &frequency);
    QueryPerformanceCounter  ((LARGE_INTEGER*) &startoffset);
    delta = 0.0f;
    time = 0.0;
}

/* void Timer::Update()
{
    unsigned long long value;
    QueryPerformanceCounter((LARGE_INTEGER*)&value);
    double curr = (double)(value - startoffset) / (double)frequency;

    delta = curr - time;
    time = curr;
} */

void
update_timer(Timer& timer)
{
    unsigned long long value;
    QueryPerformanceCounter((LARGE_INTEGER*)&value);
    //double curr = (double)(value - timer.startoffset) / (double)timer.frequency;
    float curr = (float)(value - timer.startoffset) / (float)timer.frequency;

    timer.delta = curr - timer.time;
    timer.time = curr;
}
