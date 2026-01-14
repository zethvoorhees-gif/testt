#define STB_IMAGE_IMPLEMENTATION
#include "imgui/stb_image.h"
#include "IconList.h"
#include "base64.hpp"

void writeToFile(std::string dir, std::string buf) {
    std::ofstream os(dir.c_str(), std::ios::trunc);
    os.write(buf.c_str(), buf.length());
    os.close();
}

std::string IconAssets(int Id) {
    std::string strICHero;
    switch(Id) {
	default:
	strICHero += iconHeroList[Id];
	}
	return strICHero;
}

std::string SpellAssets(int Id) {
    std::string strICHero;
    switch(Id) {
	default:
	strICHero += spellHeroList[Id];
	}
	return strICHero;
}
std::string JungleAssets(int Id) {
    std::string strICHero;
    switch(Id) {
	default:
	strICHero += JungleMonsterList[Id];
	}
	return strICHero;
}


bool LoadTextureFromFile(const char* filename, Icon* Image) {
    int image_width = 0;
    int image_height = 0;
    int n;
    unsigned char* image_data = stbi_load(filename, &image_width, &image_height, NULL, 4);
    if (image_data == NULL)
        return false;

    GLuint image_texture;
    glGenTextures(1, &image_texture);
    glBindTexture(GL_TEXTURE_2D, image_texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image_width, image_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    stbi_image_free(image_data);

    Image->texture = image_texture;
    Image->width = image_width;
    Image->height = image_height;

    return true;
}

bool isHasIcon;
void GetIcon() {
	std::string packageName = "com.mobile.legends";
	int size = sizeof(iconHeroList) / sizeof(iconHeroList[0]);
	for (int i = 0;i < size;i++) {
        Icon Test;
        string Path = "/data/data/" + packageName + "/files/";
        Path += to_string(i);
        writeToFile(Path, base64::from_base64(IconAssets(i)));
        Test.IsValid = LoadTextureFromFile(Path.c_str(), &Test);
        std::remove(Path.c_str());
        HeroIcon.push_back(Test);
    }
}

bool isHasIcon2;
void GetIcon2() {
	std::string packageName = "com.mobile.legends";
	int size = sizeof(spellHeroList) / sizeof(spellHeroList[0]);
	for (int i = 0;i < size;i++) {
        Icon Test;
        string Path = "/data/data/" + packageName + "/files/";
        Path += to_string(i);
        writeToFile(Path, base64::from_base64(SpellAssets(i)));
        Test.IsValid = LoadTextureFromFile(Path.c_str(), &Test);
        std::remove(Path.c_str());
        SpellIcon.push_back(Test);
    }
}
bool isJungleIcon;
void Monster() {
	std::string packageName = "com.mobile.legends";
	int size = sizeof(JungleMonsterList) / sizeof(JungleMonsterList[0]);
	for (int i = 0;i < size;i++) {
        Icon Test;
        string Path = "/data/data/" + packageName + "/files/";
        Path += to_string(i);
        writeToFile(Path, base64::from_base64(JungleAssets(i)));
        Test.IsValid = LoadTextureFromFile(Path.c_str(), &Test);
        std::remove(Path.c_str());
        JungleIcon.push_back(Test);
    }
}

static float ColorHealth[3] = {0.9f, 0.2f, 0.5f};
float IconAlpha = 1.0f;

void DrawIconLogo(int type, ImVec2 position, int HeroID, int Hp, int HpMax, int ICSize = 60, int ICHealthThin = 3, bool health = true) {
    auto IconI = ICTexture(HeroID);
    float a_max = ((3.14159265359f * 2));
    float XDX = (ICSize / 2 + 0.121f), XDR = ICSize / 2;
    if (IconI.IsValid) {
        if(type == 1){
            ImGui::GetBackgroundDrawList()->AddImageRounded((void*)(uintptr_t)IconI.texture, ImVec2(position.x - ICSize + XDX, position.y - ICSize + XDX), ImVec2(position.x + ICSize - XDX, position.y + ICSize - XDX), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255,255,255, IconAlpha * 255), 25.0f);
            if(health){
                ImGui::GetBackgroundDrawList()->PathArcTo(position, XDR, (-(a_max / 4.0f)) + (a_max / HpMax) * (HpMax - Hp), a_max - (a_max / 4.0f));
                ImGui::GetBackgroundDrawList()->PathStroke(IM_COL32(ColorHealth[0] * 255, ColorHealth[1] * 255, ColorHealth[2] * 255, IconAlpha * 255), ImDrawFlags_None, ICHealthThin);
            }
        }
        if(type == 2){
            ImGui::GetWindowDrawList()->AddImageRounded((void*)(uintptr_t)IconI.texture, ImVec2(position.x - ICSize + XDX, position.y - ICSize + XDX), ImVec2(position.x + ICSize - XDX, position.y + ICSize - XDX), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255,255,255, IconAlpha * 255), 25.0f);
            if(health){
                ImGui::GetWindowDrawList()->PathArcTo(position, XDR, (-(a_max / 4.0f)) + (a_max / HpMax) * (HpMax - Hp), a_max - (a_max / 4.0f));
                ImGui::GetWindowDrawList()->PathStroke(IM_COL32(ColorHealth[0] * 255, ColorHealth[1] * 255, ColorHealth[2] * 255, IconAlpha * 255), ImDrawFlags_None, ICHealthThin);
            }
        }
        if(type == 3){
            ImGui::GetForegroundDrawList()->AddImageRounded((void*)(uintptr_t)IconI.texture, ImVec2(position.x - ICSize + XDX, position.y - ICSize + XDX), ImVec2(position.x + ICSize - XDX, position.y + ICSize - XDX), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255,255,255, IconAlpha * 255), 25.0f);
            if(health){
                ImGui::GetForegroundDrawList()->PathArcTo(position, XDR, (-(a_max / 4.0f)) + (a_max / HpMax) * (HpMax - Hp), a_max - (a_max / 4.0f));
                ImGui::GetForegroundDrawList()->PathStroke(IM_COL32(ColorHealth[0] * 255, ColorHealth[1] * 255, ColorHealth[2] * 255, IconAlpha * 255), ImDrawFlags_None, ICHealthThin);
            }
        }

    }
}
void DrawIconLogo2(int type, ImVec2 position, int m_ID, int Hp, int HpMax, int ICSize = 60, int ICHealthThin = 3, bool health = true) {
    auto IconI = JungleTexture(m_ID);
    float a_max = ((3.14159265359f * 2));
    float XDX = (ICSize / 2 + 0.121f), XDR = ICSize / 2;
    if (IconI.IsValid) {
        if(type == 1){
            ImGui::GetBackgroundDrawList()->AddImageRounded((void*)(uintptr_t)IconI.texture, ImVec2(position.x - ICSize + XDX, position.y - ICSize + XDX), ImVec2(position.x + ICSize - XDX, position.y + ICSize - XDX), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255,255,255, IconAlpha * 255), 25.0f);
            if(health){
                ImGui::GetBackgroundDrawList()->PathArcTo(position, XDR, (-(a_max / 4.0f)) + (a_max / HpMax) * (HpMax - Hp), a_max - (a_max / 4.0f));
                ImGui::GetBackgroundDrawList()->PathStroke(IM_COL32(ColorHealth[0] * 255, ColorHealth[1] * 255, ColorHealth[2] * 255, IconAlpha * 255), ImDrawFlags_None, ICHealthThin);
            }
        }
        if(type == 2){
            ImGui::GetWindowDrawList()->AddImageRounded((void*)(uintptr_t)IconI.texture, ImVec2(position.x - ICSize + XDX, position.y - ICSize + XDX), ImVec2(position.x + ICSize - XDX, position.y + ICSize - XDX), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255,255,255, IconAlpha * 255), 25.0f);
            if(health){
                ImGui::GetWindowDrawList()->PathArcTo(position, XDR, (-(a_max / 4.0f)) + (a_max / HpMax) * (HpMax - Hp), a_max - (a_max / 4.0f));
                ImGui::GetWindowDrawList()->PathStroke(IM_COL32(ColorHealth[0] * 255, ColorHealth[1] * 255, ColorHealth[2] * 255, IconAlpha * 255), ImDrawFlags_None, ICHealthThin);
            }
        }
        if(type == 3){
            ImGui::GetForegroundDrawList()->AddImageRounded((void*)(uintptr_t)IconI.texture, ImVec2(position.x - ICSize + XDX, position.y - ICSize + XDX), ImVec2(position.x + ICSize - XDX, position.y + ICSize - XDX), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255,255,255, IconAlpha * 255), 25.0f);
            if(health){
                ImGui::GetForegroundDrawList()->PathArcTo(position, XDR, (-(a_max / 4.0f)) + (a_max / HpMax) * (HpMax - Hp), a_max - (a_max / 4.0f));
                ImGui::GetForegroundDrawList()->PathStroke(IM_COL32(ColorHealth[0] * 255, ColorHealth[1] * 255, ColorHealth[2] * 255, IconAlpha * 255), ImDrawFlags_None, ICHealthThin);
            }
        }

    }
}

void DrawSpellHeadField(ImVec2 position, int HeroID, int Hp, int HpMax, int sizeiconHero) {
    auto IconI = ICTexture2(HeroID);
	float a_max = ((3.14159265359f * 2));
    float XDX = (sizeiconHero / 2 + 0.121f), XDR = sizeiconHero / 2;
    if (IconI.IsValid) {
        ImGui::GetBackgroundDrawList()->AddImageRounded((void*)(uintptr_t)IconI.texture, ImVec2(position.x - sizeiconHero + XDX, position.y - sizeiconHero + XDX), ImVec2(position.x + sizeiconHero - XDX, position.y + sizeiconHero - XDX), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255,255,255, IconAlpha * 255), 25.0f);
    }
}

