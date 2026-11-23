#include "Timer.h"

Timer::Timer()
{
	// Start the timer upon initialization
	restart();
}
void Timer::restart()
{
	// Get the current time to use as the start time
	start = chrono::high_resolution_clock::now();
}

// Elapsed Time Functions
double Timer::elapsed_microseconds() const
{
	// Get the current time to use as the stop time
	auto stop = chrono::high_resolution_clock::now();
	
	// Calculate the time interval between the start and stop time (in microseconds)
	auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);

	return duration.count();
}
double Timer::elapsed_milliseconds() const
{
	// Get the current time to use as the stop time
	auto stop = chrono::high_resolution_clock::now();
	
	// Calculate the time interval between the start and stop time (in microseconds)
	auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);

	// Convert it to milliseconds (1 ms = 1,000 us)
	return duration.count() / 1e3;
}
double Timer::elapsed_seconds() const
{
	// Get the current time to use as the stop time
	auto stop = chrono::high_resolution_clock::now();
	
	// Calculate the time interval between the start and stop time (in microseconds)
	auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);

	// Convert it to seconds (1 s = 1,000,000 us)
	return duration.count() / 1e6;
}
