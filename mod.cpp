#include "mod.h"
#include "hooks.h"
#include "imgui.h"
#include "imgui_impl_dx8.h"
#include "imgui_impl_win32.h"


DataPointer(IDirect3DDevice8*, Direct3D_Device, 0x03D128B0);

extern "C"
{
	static int lifeInt = 3;
	static bool hasInit = false;
	__declspec(dllexport) void __cdecl Init(const char* path, const HelperFunctions& helper_funcs)
	{
		//Hooks WndProc so we can register mouse events
		initHooks();
	}
	__declspec(dllexport) void __cdecl OnRenderSceneStart() {
		if (!hasInit) {
			IMGUI_CHECKVERSION();
			ImGui::CreateContext();
			ImGui_ImplWin32_Init(WindowHandle);
			ImGui_ImplDX8_Init(Direct3D_Device);
			
			ImGui::StyleColorsDark();
			hasInit = true;
		}
		ImGui_ImplDX8_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		ImGui::Begin("Funniest Window Ever");
		ImGui::SliderInt("Lives", &lifeInt, 0, 127);
		ImGui::End();

	}
	__declspec(dllexport) void __cdecl OnRenderSceneEnd() {
		if (!hasInit) return;
		ImGui::Render();
		ImGui_ImplDX8_RenderDrawData(ImGui::GetDrawData());
	}

	__declspec(dllexport) void __cdecl OnFrame() {
		Lives = (char)lifeInt;
	}
	__declspec(dllexport) ModInfo SADXModInfo = { ModLoaderVer };
}