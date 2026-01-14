#include <iostream>
#include <stdio.h>
#include <string>
#include <unistd.h>
#include <stdint.h>
#include <inttypes.h>
#include <vector>
#include <map>
#include <chrono>
#include <fstream>
#include <thread>
#include <pthread.h>
#include <dirent.h>
#include <libgen.h>               
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <fcntl.h>
#include <jni.h>
#include <android/log.h>
#include <elf.h>
#include <dlfcn.h>
#include <sys/system_properties.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include "dobby/dobby.h"
#include "Includes/obfuscate.h"

#include "imgui.h"
#include "imgui_additional.h"
#include "backends/imgui_impl_android.h"
#include "backends/imgui_impl_opengl3.h"
#include "android_native_app_glue.h"
#include "fonts/GoogleSans.h"
#include "Icon.h"
#include "Iconcpp.h"
#include "imgui/ImguiPP.cpp"
#include "imgui/Gui.h"

#include "struct/Vector3.hpp"
#include "struct/Vector2.h"
#include "struct/Color.h"
#include "struct/Rect.h"
#include "struct/Quaternion.h"
#include "struct/MonoString.h"

#include "unity/fake_dlfcn.h"
#include "unity/Il2Cpp.h"
#include "unity/Tools.h"
#include "unity/Unity.h"

#include "config/Setup.h"
#include "config/touch.h"

#include "feature/GameClass.h"
#include "feature/ToString.h"
#include "feature/ToString2.h"
#include "feature/icon/DrawIcon.h"
#include "feature/RoomInfo.h"
#include "feature/DrawESP.h"
#include "feature/FullSight.h"
#include "feature/Unlock.h"

#include "Includes/Logger.h"
#include "Includes/Utils.h"
#include "Menu/Setup.h"

#include "DrawMenu.h"

#include "MRXYRO/Kuro/StrEnc.h"
#include <curl/curl.h>
#include "MRXYRO/Kuro/json.hpp"
#include "MRXYRO/Kuro/LicenseTools.h"
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>
#include <openssl/err.h>
#include <openssl/md5.h>

#define m_IL2CPPLIB "liblogic.so"

#include "Display.h"

void Render_Display(void *address, DobbyRegisterContext *ctx)
{
    dobby_enable_near_branch_trampoline();//branch on
#if defined(__arm__)
    //32bit
    auto dump = (int)(ctx->dummy_0);
    auto dump2 = (int)(ctx->dummy_1);
#elif defined(__arm64__) || defined(__aarch64__)
    //64bit
    auto dump = (int)(ctx->dmmpy_0);
    auto dump2 = (int)(ctx->dmmpy_1);
#endif
    if (!Display::m_pWindow()->getViewPort()) return;
    glWidth = Display::m_pWindow()->getWidth();
    glHeight = Display::m_pWindow()->getHeight();
	
	if (!g_Initialized) {
		ImGui::CreateContext();
		ImGuiStyle* style = &ImGui::GetStyle();
		ImGui::StyleColorsDark();
		
		ImGui::GetStyle().ScaleAllSizes(3.0f);
		
		ImGuiIO* io = &ImGui::GetIO();
		io->IniFilename = nullptr;

		ImGui_ImplAndroid_Init();
		ImGui_ImplOpenGL3_Init("#version 300 es");
		
		ImFontConfig font_cfg;
		io->Fonts->AddFontFromMemoryCompressedTTF(GoogleSans_compressed_data, GoogleSans_compressed_size, 20.0f, &font_cfg);
		
		g_Initialized = true;
    }
	
	ImGuiIO* io = &ImGui::GetIO();
	
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplAndroid_NewFrame(glWidth, glHeight);
	ImGui::NewFrame();
	
	UnlockSkin();
	
	OnTouchEvent();  
	
	DrawMenu();

    DrawESP(ImGui::GetBackgroundDrawList(), get_width(), get_height(), get_dpi());
    
    if(Esp.RoomInfo.Screen){
        Cimod_Screen(ImGui::GetBackgroundDrawList(),ImVec2(get_width(), get_height()));
    }
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	if (clearMousePos) {
        io->MousePos = ImVec2(-1, -1);
        clearMousePos = false;
    }
	if (!isHasIcon) {
		GetIcon();
		isHasIcon = true;
	}
	if (!isHasIcon2) {
		GetIcon2();
		isHasIcon2 = true;
	}
	if (!isJungleIcon) {
		Monster();
		isJungleIcon = true;
	}
	
	
}

	void SwapBuffers_handler(void *address, DobbyRegisterContext *ctx)
    {
        static int count = 0;
        if (count < 25){
            dobby_disable_near_branch_trampoline();//branch off
            count++; //Delay for fix Sandbox etc.
        }else {
            Render_Display(address, ctx);
        }
}


void *main_thread(void *) {
    while (!m_IL2CPP) {
        m_IL2CPP = Tools::GetBaseAddress(m_IL2CPPLIB);
        sleep(1);
    }

while (!m_ANDROID) {
  m_ANDROID = dlopen_ex("libandroid.so", RTLD_NOW);
  sleep(1);
 }
 
while (!m_INPUT) {
  m_INPUT = dlopen_ex("libinput.so", RTLD_NOW);
  sleep(1);
 }


while (!m_EGL) {
        m_EGL = dlopen_ex("libEGL.so", RTLD_NOW);
        sleep(1);
    }
    
#define oxorany(str) (str)

void *find_this = DobbySymbolResolver(0, oxorany("eglSwapBuffers"));
if (0 != find_this) {
    DobbyInstrument(find_this, SwapBuffers_handler);
}


    Il2CppAttach(m_IL2CPPLIB);
    sleep(5);


	Tools::Hook((void *) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE(""), OBFUSCATE("ShowEntity"), OBFUSCATE("CanSight"), 1), (void *) _FullSight, (void **) &oFullSight);
	
	
    FullSightHook();
	UnlockSkin();
    pthread_t t;
    return 0;
}


jint (JNICALL *Real_JNI_OnLoad)(JavaVM *vm, void *reserved);
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *env;

    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) {
        return JNI_ERR;
    }
	g_vm = vm;

	std::string apkPkg = getPackageName(GetJNIEnv(g_vm));
	std::string libAkSound = std::string(OBFUSCATE("libAkSoundEngine.so"));
    std::string libAkSoundOri1 = std::string(OBFUSCATE("libAkSoundEngine+.bytes"));
    std::string libAkSoundOri2 = std::string(OBFUSCATE("libAkSoundEngine2.so"));

    std::string localPath = std::string(OBFUSCATE("/storage/emulated/0/Android/data/")) + apkPkg + std::string(OBFUSCATE("/files/dragon2017/assets/comlibs/")) + std::string(ARCH);
    std::string rootPath = std::string(OBFUSCATE("/data/data/")) + apkPkg + std::string(OBFUSCATE("/app_libs"));
    std::string pathAkSound = rootPath + std::string(OBFUSCATE("/")) + libAkSound;
    std::string pathAkSoundOri1 = localPath + std::string(OBFUSCATE("/")) + libAkSoundOri1;
    std::string pathAkSoundOri2 = rootPath + std::string(OBFUSCATE("/")) + libAkSoundOri2;

    if (CopyFile(pathAkSoundOri1.c_str(), pathAkSoundOri2.c_str())) {
        void *handle = dlopen(pathAkSoundOri2.c_str(), RTLD_NOW);
        if (!handle) {
            handle = dlopen(pathAkSoundOri2.c_str(), RTLD_NOW);
            sleep(1);
        }
        auto Hook_JNI_OnLoad = dlsym(handle, OBFUSCATE("JNI_OnLoad"));
        if (Hook_JNI_OnLoad) {
            Real_JNI_OnLoad = decltype(Real_JNI_OnLoad)(Hook_JNI_OnLoad);
            pthread_t t;
            pthread_create(&t, nullptr, main_thread, nullptr);
            if (CheckFile(pathAkSoundOri2.c_str())) {
                std::remove(pathAkSound.c_str());
                std::rename(pathAkSoundOri2.c_str(), pathAkSound.c_str());
            }
            return Real_JNI_OnLoad(vm, reserved);
        }
    }
    return JNI_ERR;
	}
/*



__attribute__((constructor))
void lib_main() {
    pthread_t ptid;
    pthread_create(&ptid, NULL, main_thread, NULL);
}

JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *env;
    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) {
        return JNI_ERR;
    }
    return JNI_VERSION_1_6;
}

*/

