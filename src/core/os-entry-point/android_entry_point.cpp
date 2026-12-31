
#ifdef PLATFORM_ANDROID

#include <jni.h>

#include <game-activity/native_app_glue/android_native_app_glue.h>

#include <the-engine/core/engine-interface/android_engine.h>
#include <the-engine/core/application.h>


#include <the-engine/platform/backend/android/android_platform.h>
#include <the-engine/utils/stop_watch.h>
#include <assert.h>
#include <cstdint>
#include <memory>




	extern "C"
	{



		struct EngineContext
		{
			//std::unique_ptr<TheEngine::Application> app;
            TheEngine::Application* app{nullptr};
			std::unique_ptr<TheEngine::AndroidEngine> engine;
		};

		inline EngineContext* getEngineContext(android_app* pApp)
		{
			if (!pApp->userData)
			{
				// retunr nullptr?
				assert(false);
			}
			return reinterpret_cast<EngineContext*>(pApp->userData);
		}

		inline void checkIfEngineContextIsValid(EngineContext* engineContext)
		{
			if (!engineContext)
			{
				assert(false);
			}

		}

		inline TheEngine::AndroidEngine& getEngine(EngineContext& engineContext)
		{
			return *engineContext.engine;
		}







		void onInputEvent(struct android_app* app)
		{
		

			auto inputBuffer = android_app_swap_input_buffers(app);

			if (inputBuffer) 
			{

				EngineContext* engineContext = getEngineContext(app);
					if (engineContext)
					{
						auto& engine = getEngine(*engineContext);
						engine.getAndroidPlatform().passInAndroidInputBuffer(inputBuffer);
					}
				
			}


		}




		void handle_cmd(android_app* pApp, int32_t cmd) 
		{
			EngineContext* engineContext = getEngineContext(pApp);

			if(engineContext)
				{

				auto& engine = getEngine(*engineContext);
				engine.getAndroidPlatform().handleCmd(cmd);

				}
		}


		bool motion_event_filter_func(const GameActivityMotionEvent* motionEvent) 
		{
			auto sourceClass = motionEvent->source & AINPUT_SOURCE_CLASS_MASK;
			return (sourceClass == AINPUT_SOURCE_CLASS_POINTER ||
				sourceClass == AINPUT_SOURCE_CLASS_JOYSTICK);
		}


		TheEngine::StopWatch stopWatch{};
		void android_main(struct android_app* pApp) 
		{

			assert(pApp != nullptr);

			TheEngine::Application* app = TheEngine::createApplication();

			assert(app != nullptr);


			EngineContext engineContext{};

			engineContext.engine = std::make_unique<TheEngine::AndroidEngine>(app->getEngineConfiguration());
			engineContext.engine->getAndroidPlatform().setAndroidApp(*pApp);

			pApp->onAppCmd = handle_cmd;
			pApp->userData = &engineContext;

			app->onInit(*engineContext.engine);

			engineContext.app = app;

			android_app_set_motion_event_filter(pApp, motion_event_filter_func);


			do {
	
				bool done = false;
				while (!done) 
				{
					// 0 is non-blocking.
					int timeout = 0;
					int events;

					android_poll_source* pSource;

					int result = ALooper_pollOnce(timeout, 
						nullptr,
						&events,
						reinterpret_cast<void**>(&pSource));

					switch (result) 
					{

					case ALOOPER_POLL_TIMEOUT:

						[[clang::fallthrough]];

					case ALOOPER_POLL_WAKE:
	
						done = true;
						break;

					case ALOOPER_EVENT_ERROR:

						//aout << "ALooper_pollOnce returned an error" << std::endl;
						break;

					case ALOOPER_POLL_CALLBACK:
						break;

					default:
						if (pSource) 
						{
							pSource->process(pApp, pSource);
						}
					}
				}


				if (pApp->userData)
				{

					onInputEvent(pApp);

					auto* pEngineContext = getEngineContext(pApp);
					checkIfEngineContextIsValid(pEngineContext);
                    if(!pEngineContext->engine || !pEngineContext->app)
                    {
                        continue;
                    }


					auto& engine = getEngine(*pEngineContext);


				
					engine.run(*pEngineContext->app);
					app->onUpdate(stopWatch.setOriginNowAndGetDeltaTimeInMs());
				
				
				}
			} while (!pApp->destroyRequested);

			delete app;
		}
	}



#endif