#include <curl/curl.h>
#include "StrEnc.h"


#if defined(__aarch64__)
#define ABI  OBFUSCATE(" [x64]")
#define ARCH OBFUSCATE("arm64-v8a")
#else
#define ABI  OBFUSCATE(" [x32]")
#define ARCH OBFUSCATE("armeabi-v7a")
#endif

JavaVM *g_vm;

JNIEnv* GetJNIEnv(JavaVM* vm) {
    JNIEnv* jni_env = 0;
    vm->AttachCurrentThread(&jni_env, 0);
    return jni_env;
}

jobject getJNIContext(JNIEnv *env) {
    jclass activityThreadCls = env->FindClass("android/app/ActivityThread");
    jmethodID currentActivityThread = env->GetStaticMethodID(activityThreadCls, "currentActivityThread", "()Landroid/app/ActivityThread;");
    jobject activityThreadObj = env->CallStaticObjectMethod(activityThreadCls, currentActivityThread);
    jmethodID getApplication = env->GetMethodID(activityThreadCls, "getApplication", "()Landroid/app/Application;");
    jobject context = env->CallObjectMethod(activityThreadObj, getApplication);
    return context;
}

const char *GetAndroidID(JNIEnv *env, jobject context) {
    jclass contextClass = env->FindClass(OBFUSCATE("android/content/Context"));
    jmethodID getContentResolverMethod = env->GetMethodID(contextClass,OBFUSCATE("getContentResolver"),OBFUSCATE("()Landroid/content/ContentResolver;"));
    jclass settingSecureClass = env->FindClass(OBFUSCATE("android/provider/Settings$Secure"));
    jmethodID getStringMethod = env->GetStaticMethodID(settingSecureClass,OBFUSCATE("getString"), OBFUSCATE("(Landroid/content/ContentResolver;Ljava/lang/String;)Ljava/lang/String;"));

    auto obj = env->CallObjectMethod(context, getContentResolverMethod);
    auto str = (jstring) env->CallStaticObjectMethod(settingSecureClass, getStringMethod, obj,env->NewStringUTF(OBFUSCATE("android_id")));
    return env->GetStringUTFChars(str, 0);
}

const char *GetDeviceModel(JNIEnv *env) {
    jclass buildClass = env->FindClass(OBFUSCATE("android/os/Build"));
    jfieldID modelId = env->GetStaticFieldID(buildClass, OBFUSCATE("MODEL"),OBFUSCATE("Ljava/lang/String;"));

    auto str = (jstring) env->GetStaticObjectField(buildClass, modelId);
    return env->GetStringUTFChars(str, 0);
}

const char *GetDeviceBrand(JNIEnv *env) {
    jclass buildClass = env->FindClass(OBFUSCATE("android/os/Build"));
    jfieldID modelId = env->GetStaticFieldID(buildClass, OBFUSCATE("BRAND"),OBFUSCATE("Ljava/lang/String;"));

    auto str = (jstring) env->GetStaticObjectField(buildClass, modelId);
    return env->GetStringUTFChars(str, 0);
}

const char *GetDeviceUniqueIdentifier(JNIEnv *env, const char *uuid) {
    jclass uuidClass = env->FindClass(OBFUSCATE("java/util/UUID"));

    auto len = strlen(uuid);

    jbyteArray myJByteArray = env->NewByteArray(len);
    env->SetByteArrayRegion(myJByteArray, 0, len, (jbyte *) uuid);

    jmethodID nameUUIDFromBytesMethod = env->GetStaticMethodID(uuidClass,OBFUSCATE("nameUUIDFromBytes"),OBFUSCATE("([B)Ljava/util/UUID;"));
    jmethodID toStringMethod = env->GetMethodID(uuidClass, OBFUSCATE("toString"),OBFUSCATE("()Ljava/lang/String;"));

    auto obj = env->CallStaticObjectMethod(uuidClass, nameUUIDFromBytesMethod, myJByteArray);
    auto str = (jstring) env->CallObjectMethod(obj, toStringMethod);
    return env->GetStringUTFChars(str, 0);
}

std::string getPackageName(JNIEnv *env) {
	jobject context = getJNIContext(env);
    jclass contextClass = env->FindClass("android/content/Context");
    jmethodID getPackageNameId = env->GetMethodID(contextClass, "getPackageName", "()Ljava/lang/String;");
    auto str = (jstring) env->CallObjectMethod(context, getPackageNameId);
    const char* chars = env->GetStringUTFChars(str, 0);
	return std::string(chars);
}

bool deleteFile(JNIEnv *env, std::string filename) {
	std::string fullpath = "/data/data/" + getPackageName(env) + "/files/" + filename;
	return unlink(fullpath.c_str()) == 0;
}

bool removeFilesExcept(JNIEnv *env, const std::vector<std::string>& filesToKeep) {
    std::string folderPath;
    #ifdef __aarch64__
    folderPath = "/storage/emulated/0/Android/data/" + getPackageName(env) + "/files/dragon2017/assets/comlibs/arm64-v8a/";
    #else
    folderPath = "/storage/emulated/0/Android/data/" + getPackageName(env) + "/files/dragon2017/assets/comlibs/armeabi-v7a/";
    #endif
    DIR *dir;
    struct dirent *entry;
    if ((dir = opendir(folderPath.c_str())) != NULL) {
        while ((entry = readdir(dir)) != NULL) {
            std::string filename = entry->d_name;
            if (filename != "." && filename != ".." && std::find(filesToKeep.begin(), filesToKeep.end(), filename) == filesToKeep.end()) {
                std::string fullpath = folderPath + filename;
                unlink(fullpath.c_str());
            }
        }
        closedir(dir);
    }
    return true;
}

bool CopyFile(const char *in, const char *out) {
    std::ifstream src(in, std::ios::binary);
    std::ofstream dest(out, std::ios::binary);
    dest << src.rdbuf();
    return src && dest;
}

bool CheckFile(const std::string &name) {
    std::ifstream f(name.c_str());
    return f.good();
}


struct MemoryStruct {
    char *memory;
    size_t size;
};

static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct MemoryStruct *mem = (struct MemoryStruct *) userp;

    mem->memory = (char *) realloc(mem->memory, mem->size + realsize + 1);
    if (mem->memory == NULL) {
        return 0;
    }

    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;

    return realsize;
}
