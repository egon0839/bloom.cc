#include "../Includes.h"

void Gui::Initialize(unsigned int uFontFlags)
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::StyleColorsDark();
    
    ImFontConfig imVerdanaConfig = { };
    imVerdanaConfig.FontBuilderFlags = ImGuiFreeTypeBuilderFlags::ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags::ImGuiFreeTypeBuilderFlags_Bold;
    Fonts::Default = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\Verdana.ttf", 20, &imVerdanaConfig, io.Fonts->GetGlyphRangesCyrillic());
    Fonts::ESP = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\Verdana.ttf", 10, &imVerdanaConfig, io.Fonts->GetGlyphRangesCyrillic());
    m_bInitialized = ImGuiFreeType::BuildFontAtlas(io.Fonts, uFontFlags);
}

void Gui::Update(ImGuiIO& io)
{
    io.MouseDrawCursor = m_bOpen;
    if (m_bOpen)
    {
        POINT p;
        if (GetCursorPos(&p))
            io.MousePos = ImVec2(static_cast<float>(p.x), static_cast<float>(p.y));
    }
}

void Gui::Render()
{
    if (!m_bInitialized) return;

    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowSize(ImVec2(900, 550));
    ImGui::Begin(X("bloom.cc | CS2 Internal"), nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse);
    {
        // Get window draw list for custom rendering
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        
        // Bloom.cc watermark
        ImVec2 watermarkPos = ImVec2(io.DisplaySize.x - 100, 20);
        drawList->AddText(watermarkPos, IM_COL32(180, 100, 255, 255), X("bloom.cc"));
        
        // Tab bar
        if (ImGui::Button(X("Aimbot"), ImVec2(100, 35))) Tabs::m_iCurrentTab = 0;
        ImGui::SameLine();
        if (ImGui::Button(X("RCS"), ImVec2(100, 35))) Tabs::m_iCurrentTab = 1;
        ImGui::SameLine();
        if (ImGui::Button(X("Trigger"), ImVec2(100, 35))) Tabs::m_iCurrentTab = 2;
        ImGui::SameLine();
        if (ImGui::Button(X("ESP"), ImVec2(100, 35))) Tabs::m_iCurrentTab = 3;
        ImGui::SameLine();
        if (ImGui::Button(X("Misc"), ImVec2(100, 35))) Tabs::m_iCurrentTab = 4;
        ImGui::SameLine();
        if (ImGui::Button(X("Config"), ImVec2(100, 35))) Tabs::m_iCurrentTab = 5;
        
        ImGui::Separator();
        
        switch (Tabs::m_iCurrentTab)
        {
        case 0: // Aimbot
            CONFIG_DRAW_BOOL(X("Enable Aimbot"), g_Variables.m_AimBot.m_bEnableAimbot, true);
            CONFIG_DRAW_INT_KEY(X("Aim Key"), g_Variables.m_AimBot.m_iAimbotKey, true);
            ImGui::Separator();
            CONFIG_DRAW_BOOL(X("Rage Mode"), g_Variables.m_AimBot.m_bRageMode, false);
            CONFIG_DRAW_BOOL(X("Silent Aim"), g_Variables.m_AimBot.m_bSilentAim, false);
            CONFIG_DRAW_BOOL(X("Auto Fire"), g_Variables.m_AimBot.m_bAutoFire, false);
            ImGui::Separator();
            CONFIG_DRAW_FLOAT(X("Smoothing"), g_Variables.m_AimBot.m_flSmoothing, 1.0f, 50.0f, true);
            CONFIG_DRAW_FLOAT(X("FOV"), g_Variables.m_AimBot.m_flFOV, 1.0f, 180.0f, true);
            CONFIG_DRAW_FLOAT(X("Max Distance"), g_Variables.m_AimBot.m_flMaxDistance, 100.0f, 5000.0f, true);
            ImGui::Separator();
            ImGui::Text(X("Bone Selection"));
            if (ImGui::RadioButton(X("Head"), g_Variables.m_AimBot.m_iTargetBone == 0)) g_Variables.m_AimBot.m_iTargetBone = 0;
            ImGui::SameLine();
            if (ImGui::RadioButton(X("Neck"), g_Variables.m_AimBot.m_iTargetBone == 1)) g_Variables.m_AimBot.m_iTargetBone = 1;
            ImGui::SameLine();
            if (ImGui::RadioButton(X("Chest"), g_Variables.m_AimBot.m_iTargetBone == 2)) g_Variables.m_AimBot.m_iTargetBone = 2;
            ImGui::SameLine();
            if (ImGui::RadioButton(X("Stomach"), g_Variables.m_AimBot.m_iTargetBone == 3)) g_Variables.m_AimBot.m_iTargetBone = 3;
            break;
            
        case 1: // RCS  
            CONFIG_DRAW_BOOL(X("Enable RCS"), g_Variables.m_RCS.m_bEnableRCS, true);
            CONFIG_DRAW_FLOAT(X("RCS Strength"), g_Variables.m_RCS.m_flRCSStrength, 0.0f, 10.0f, true);
            CONFIG_DRAW_FLOAT(X("Smoothing"), g_Variables.m_RCS.m_flRCSSmoothing, 1.0f, 20.0f, true);
            break;
            
        case 2: // Triggerbot
            CONFIG_DRAW_BOOL(X("Enable Triggerbot"), g_Variables.m_TriggerBot.m_bEnableTriggerbot, true);
            CONFIG_DRAW_INT_KEY(X("Trigger Key"), g_Variables.m_TriggerBot.m_iTriggerKey, true);
            CONFIG_DRAW_INT(X("Delay (ms)"), g_Variables.m_TriggerBot.m_iTriggerDelay, 0, 500, true);
            ImGui::Separator();
            CONFIG_DRAW_BOOL(X("Head Only"), g_Variables.m_TriggerBot.m_bTriggerHeadOnly, false);
            CONFIG_DRAW_BOOL(X("Smoke Check"), g_Variables.m_TriggerBot.m_bTriggerSmokeCheck, false);
            CONFIG_DRAW_BOOL(X("Flash Check"), g_Variables.m_TriggerBot.m_bTriggerFlashCheck, false);
            break;
            
        case 3: // ESP
            CONFIG_DRAW_BOOL(X("Enable ESP"), g_Variables.m_ESP.m_bEnableESP, true);
            ImGui::Separator();
            CONFIG_DRAW_BOOL(X("Box"), g_Variables.m_ESP.m_bBox, false);
            CONFIG_DRAW_BOOL(X("Name"), g_Variables.m_ESP.m_bName, false);
            CONFIG_DRAW_BOOL(X("Health"), g_Variables.m_ESP.m_bHealth, false);
            CONFIG_DRAW_BOOL(X("Weapon"), g_Variables.m_ESP.m_bWeapon, false);
            CONFIG_DRAW_BOOL(X("Distance"), g_Variables.m_ESP.m_bDistance, false);
            CONFIG_DRAW_BOOL(X("Skeleton"), g_Variables.m_ESP.m_bSkeleton, false);
            CONFIG_DRAW_BOOL(X("Snaplines"), g_Variables.m_ESP.m_bSnaplines, false);
            ImGui::Separator();
            CONFIG_DRAW_BOOL(X("Show Team"), g_Variables.m_ESP.m_bShowTeam, false);
            CONFIG_DRAW_BOOL(X("Visible Only"), g_Variables.m_ESP.m_bVisibleOnly, false);
            ImGui::Separator();
            ImGui::Text(X("Enemy Color"));
            ImGui::SameLine();
            ImGui::ColorPicker3(X("##enemy"), &g_Variables.m_ESP.m_flEnemyColorR, false);
            ImGui::Text(X("Team Color"));
            ImGui::SameLine();
            ImGui::ColorPicker3(X("##team"), &g_Variables.m_flTeamColorR, false);
            CONFIG_DRAW_FLOAT(X("Max Distance"), g_Variables.m_ESP.m_flMaxESPDistance, 100.0f, 3000.0f, true);
            break;
            
        case 4: // Misc
            ImGui::Text(X("Bunnyhop"));
            CONFIG_DRAW_BOOL(X("Enable Bhop"), g_Variables.m_Misc.m_bEnableBhop, true);
            CONFIG_DRAW_INT_KEY(X("Bhop Key"), g_Variables.m_Misc.m_iBhopKey, true);
            CONFIG_DRAW_INT(X("Min Hops"), g_Variables.m_Misc.m_iBhopMinHops, 1, 15, true);
            CONFIG_DRAW_INT(X("Max Hops"), g_Variables.m_Misc.m_iBhopMaxHops, 1, 15, true);
            ImGui::Separator();
            
            ImGui::Text(X("Radar"));
            CONFIG_DRAW_BOOL(X("Enable Radar"), g_Variables.m_Misc.m_bEnableRadar, true);
            CONFIG_DRAW_INT(X("Range"), g_Variables.m_Misc.m_iRadarRange, 500, 3000, true);
            ImGui::Separator();
            
            ImGui::Text(X("FOV"));
            CONFIG_DRAW_BOOL(X("FOV Changer"), g_Variables.m_Misc.m_bFOVChanger, true);
            CONFIG_DRAW_FLOAT(X("Custom FOV"), g_Variables.m_Misc.m_flCustomFOV, 60.0f, 160.0f, true);
            ImGui::Separator();
            
            ImGui::Text(X("Third Person"));
            CONFIG_DRAW_BOOL(X("Enable"), g_Variables.m_Misc.m_bThirdPerson, true);
            CONFIG_DRAW_INT_KEY(X("Toggle Key"), g_Variables.m_Misc.m_iThirdPersonKey, true);
            break;
            
        case 5: // Config
            ImGui::BeginColumns(X("##cfg"), 2, ImGuiColumnsFlags_NoResize);
            {
                static int nSelected = -1;
                if (ImGui::BeginListBox(X("##cfg-list"), ImVec2(-1, -1)))
                {
                    for (size_t uIndex = 0U; uIndex < Config::m_vecFileNames.size(); uIndex++)
                    {
                        if (ImGui::Selectable(Config::m_vecFileNames.at(uIndex).c_str(), uIndex == nSelected, ImGuiSelectableFlags_DontClosePopups, ImVec2(0, 0)))
                            nSelected = uIndex;
                    }
                    ImGui::EndListBox();
                }
                ImGui::NextColumn();
                
                static std::string strConfigFile;
                ImGui::InputTextWithHint(X("##cfg-name"), X("Enter filename..."), &strConfigFile);
                if (ImGui::Button(X("Create"), ImVec2(0, 0)))
                {
                    Config::Save(strConfigFile);
                    strConfigFile.clear();
                    Config::Refresh();
                }
                if (ImGui::Button(X("Refresh"), ImVec2(0, 0)))
                    Config::Refresh();
                if (nSelected != -1)
                {
                    if (ImGui::Button(X("Save"), ImVec2(0, 0)))
                        Config::Save(Config::m_vecFileNames.at(nSelected));
                    if (ImGui::Button(X("Load"), ImVec2(0, 0)))
                    {
                        Config::Load(Config::m_vecFileNames.at(nSelected));
                        // Apply loaded config
                    }
                    if (ImGui::Button(X("Delete"), ImVec2(0, 0)))
                    {
                        Config::Remove(Config::m_vecFileNames.at(nSelected));
                        Config::Refresh();
                        nSelected = -1;
                    }
                }
            }
            ImGui::EndColumns();
            break;
        }
        
        ImGui::End();
    }
}