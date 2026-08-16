#include <S_Make_Project_Template/SdlApp.hpp>
#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#endif

#if defined(_WIN32) || defined(_WIN64)
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow)
#else
int main(int argc, char* argv[])
#endif
{
	SdlApp app("Basic SDL2 App", 800, 600);
	app.run();

	return 0;
}