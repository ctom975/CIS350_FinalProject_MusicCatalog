#pragma once
#include <chrono>

using namespace std;

class Timer
{
	private:
		// Time point is a specific point in time. In this case, the start time
		chrono::high_resolution_clock::time_point start;
	public:
		Timer();
		void restart();

		// Elapsed Time Functions
		double elapsed_microseconds() const;
		double elapsed_milliseconds() const;
		double elapsed_seconds() const;
};