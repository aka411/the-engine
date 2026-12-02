#pragma once


struct android_input_buffer;

namespace TheEngine::Platform
{
	class AndroidInputSystem
	{
	private:


	public:

		AndroidInputSystem();

		//Android specific Method
		void passInAndroidInputBuffer(android_input_buffer* inputBuffer);


	};



}