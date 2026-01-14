#pragma once




void DrawMenu(){

    const ImVec2 window_size = ImVec2(600, 500); // Ukuran awal diperbesar sedikit
    const char* window_title = "Dev Source Fix";
    const char* name = "Mobile Legends";
    const char* version = "Fuck Leakerz!!";
    
   ImGui::SetNextWindowSize(window_size);
   if (ImGui::Begin(window_title, nullptr))
    {
        ImGui::TextColored(ImVec4(1, 1, 1, 1), "Name : %s",name);
        ImGui::TextColored(ImVec4(1, 1, 1, 1), "Version : %s",version);
        ImGui::Text("FPS : %.3f ms (%.1f)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
    
        ImVec2 cursor_pos = ImGui::GetCursorScreenPos();
        ImGui::GetWindowDrawList()->AddLine(cursor_pos,
        ImVec2(cursor_pos.x + ImGui::GetContentRegionAvail().x, cursor_pos.y),
        ImGui::GetColorU32(ImGuiCol_Text));
        ImGui::Spacing();
   
        if (ImGui::CollapsingHeader("ESP ENEMY")) {
        ImGui::Checkbox("ESP LINE",&Config.ESP.Player.Line);
        ImGui::Checkbox("ESP BOX",&Config.ESP.Player.Box);
		ImGui::Checkbox("ESP HEALTH",&Config.ESP.Player.Health);
		ImGui::Checkbox("ESP NAME",&Config.ESP.Player.Name);
		ImGui::Checkbox("ICON HERO",&Config.ESP.Player.IconHero);
		ImGui::Checkbox("ESP DISTANCE",&Config.ESP.Player.Distance);
		ImGui::Text("DRONEVIEW");
		ImGui::SliderFloat("##DroneView", &SetFieldOfView, 0.f, 50.f);
        ImGui::Separator();
        }
		if (ImGui::CollapsingHeader("ESP MONSTER")) {
        ImGui::Checkbox("MONSTER BOX",&Config.ESP.Monster.Box);
		ImGui::Checkbox("MONSTER HEALTH",&Config.ESP.Monster.Health);
		ImGui::Checkbox("MONSTER NAME",&Config.ESP.Monster.Name);
		ImGui::Checkbox("ICON MONSTER",&Config.ESP.Monster.MonsterIcon);
		ImGui::Checkbox("MONSTER AlERT",&Config.ESP.Monster.Alert);
        ImGui::Separator();
        }
	    if (ImGui::CollapsingHeader("VISUAL")) {
	    ImGui::Checkbox("MAPHECK",&FullSight);
		ImGui::Checkbox("UNLOCK SKIN",&Config.Visual.UnlockSkin);
        ImGui::Separator();
        }
		if (ImGui::CollapsingHeader("ROOM INFO")) {
        ImGui::Checkbox("ENABLE ROOM",&Esp.RoomInfo.Screen);
		ImGui::Checkbox("SHOW NAME",&Esp.RoomInfo.Name);
		ImGui::Checkbox("SHOW RANK",&Esp.RoomInfo.Rank);
		ImGui::Checkbox("SHOW HERO",&Esp.RoomInfo.Hero);
		ImGui::Checkbox("SHOW TEAM",&Esp.RoomInfo.Team);
		ImGui::Checkbox("SHOW SPELL",&Esp.RoomInfo.Spell);
        ImGui::Separator();
        }
        if (ImGui::CollapsingHeader("COLOR")) {
        if (ImGui::Button("Dark"))
           ImGui::StyleColorsDark();
           ImGui::SameLine();
        if (ImGui::Button("Light"))
           ImGui::StyleColorsLight();
           ImGui::SameLine();
        if (ImGui::Button("Classic"))
            ImGui::StyleColorsClassic();  
         ImGui::Separator();
        }
     
     ImGui::End();
    }
}

