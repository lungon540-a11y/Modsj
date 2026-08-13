#include <imports.h>
#include <imguiconfig.h>
#include "ESP.h"
#include "particles.h"
#include "Firewall1.h"
#include "aimbot.h"
#include <string>
#include <chrono>

#ifndef OBFUSCATE
#define OBFUSCATE(str) str
#endif

#define rgba(r,g,b,a) ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f)

static bool g_isMenuVisible = false;
static ImVec2 floatingBtnPos = ImVec2(175, 100);

void DrawFloatingMenuButton() {
    ImGuiIO& io = ImGui::GetIO();
    ImDrawList* draw = ImGui::GetForegroundDrawList();

    const float width = 300.0f;
    const float height = 50.0f;

    ImVec2 min(floatingBtnPos.x - width * 0.5f, floatingBtnPos.y - height * 0.5f);
    ImVec2 max(floatingBtnPos.x + width * 0.5f, floatingBtnPos.y + height * 0.5f);

    float corner_radius = 10.0f;

    draw->AddRectFilled(min, max, IM_COL32(20, 20, 25, 175), corner_radius);

    draw->AddRect(min, max, IM_COL32(255, 0, 0, 255), corner_radius, 0, 1.0f);

    const char* text = "HG CHEAT APK MOD V2.0";
    ImVec2 textSize = ImGui::CalcTextSize(text);
    ImVec2 textPos(
        floatingBtnPos.x - textSize.x * 0.5f,
        floatingBtnPos.y - textSize.y * 0.5f
    );

    draw->AddText(textPos, IM_COL32(255, 255, 255, 255), text);

    bool hovered =
        io.MousePos.x >= min.x && io.MousePos.x <= max.x &&
        io.MousePos.y >= min.y && io.MousePos.y <= max.y;

    if (hovered && ImGui::IsMouseClicked(0)) {
        g_isMenuVisible = !g_isMenuVisible;
    }

    if (hovered && ImGui::IsMouseDragging(0)) {
        floatingBtnPos = io.MousePos;
    }
}

bool init = true;

static ParticleSystem particleSystem(150, 0.05f);
static auto lastTime = std::chrono::high_resolution_clock::now();

void ApplyHgTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;


    colors[ImGuiCol_WindowBg]         = ImColor(10, 10, 20, 255);
    colors[ImGuiCol_ChildBg]          = ImColor(15, 20, 30, 255);
    
    colors[ImGuiCol_TitleBg]          = ImColor(0, 0, 0, 255);
    colors[ImGuiCol_TitleBgActive]    = ImColor(0, 0, 0, 255);
    colors[ImGuiCol_TitleBgCollapsed] = ImColor(0, 0, 0, 255);
    
    colors[ImGuiCol_PopupBg]          = ImColor(0, 0, 0, 255);

    colors[ImGuiCol_Button]           = ImColor(105, 15, 20, 255);
    colors[ImGuiCol_ButtonHovered]    = ImColor(100, 10, 15, 255);
    colors[ImGuiCol_ButtonActive]     = ImColor(95, 5, 10, 255);

    colors[ImGuiCol_Header]           = ImColor(0, 0, 0, 255);
    colors[ImGuiCol_HeaderHovered]    = ImColor(0, 0, 0, 255);
    colors[ImGuiCol_HeaderActive]     = ImColor(0, 0, 0, 255);
 
    colors[ImGuiCol_FrameBg]          = ImColor(27, 31, 42, 255);
    colors[ImGuiCol_FrameBgHovered]   = ImColor(25, 29, 40, 255);
    colors[ImGuiCol_FrameBgActive]    = ImColor(23, 27, 38, 255);
    

    colors[ImGuiCol_SliderGrab]       = ImColor(245, 0, 0, 255);
    colors[ImGuiCol_SliderGrabActive] = ImColor(230, 0, 0, 255);

    colors[ImGuiCol_CheckMark]        = ImColor(255, 0, 0, 255);

    colors[ImGuiCol_Border]           = ImColor(255, 255, 255, 35);
    colors[ImGuiCol_BorderShadow]     = ImColor(0, 0, 0, 0);
    
    style.WindowBorderSize  = 0.0f;
    style.FrameBorderSize   = 0.0f;
    style.TabBorderSize     = 0.0f;

    style.FramePadding      = ImVec2(8, 7);
    style.WindowPadding     = ImVec2(10, 10);
    style.FrameRounding     = 8.0f;
    style.GrabRounding      = 12.0f;
    style.WindowRounding    = 10.0f;
    style.PopupRounding     = 6.0f;
    style.ScrollbarRounding = 6.0f;
    style.TabRounding       = 6.0f;
    style.GrabMinSize       = 15.0f;

    style.WindowTitleAlign  = ImVec2(0.5f, 0.5f);
    style.ItemSpacing       = ImVec2(8, 4);
    style.ItemInnerSpacing  = ImVec2(8, 6);
    style.IndentSpacing     = 25.0f;
    style.ScrollbarSize     = 20.0f;
}

void DrawHorizontalLine(float extraTopSpace, float extraBottomSpace, ImVec4 color) {
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    draw_list->AddLine(ImVec2(p.x, p.y), 
    ImVec2(p.x + ImGui::GetContentRegionAvail().x, p.y),
    ImColor(color), 0.5f);
}

inline bool KuydumTabButton(const char* label, ImTextureID user_image, bool selected, ImVec2 size_arg) {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);

    float icon_size = 24.0f; 
    float icon_spacing = 12.0f;
    float padding_left = 12.0f;

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 size = ImGui::CalcItemSize(
        size_arg,
        label_size.x + padding_left * 2.0f + icon_size + icon_spacing,
        label_size.y + style.FramePadding.y * 2.0f
    );

    const ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
    ImGui::ItemSize(size, style.FramePadding.y);
    if (!ImGui::ItemAdd(bb, id)) return false;

    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

    float rounding = 12.0f;

    ImColor bgColor = hovered 
        ? ImColor(15, 20, 30, 255) 
        : ImColor(15, 20, 30, 255);

    window->DrawList->AddRectFilled(bb.Min, bb.Max, bgColor, rounding);

    ImColor borderColor = selected 
        ? ImColor(230, 0, 0, 255)
        : ImColor(255, 255, 255, 50);

    float lineThickness = 0.5f;
    window->DrawList->AddRect(bb.Min, bb.Max, borderColor, rounding, 0, lineThickness);

    if (user_image != nullptr) {
        ImVec2 icon_pos_min = ImVec2(
            bb.Min.x + padding_left,
            bb.Min.y + (size.y - icon_size) * 0.5f
        );

        ImVec2 icon_pos_max = ImVec2(
            icon_pos_min.x + icon_size,
            icon_pos_min.y + icon_size
        );
        
        ImU32 icon_tint = selected 
            ? ImGui::GetColorU32(ImVec4(1,1,1,1)) 
            : ImGui::GetColorU32(ImVec4(0.7f, 0.7f, 0.7f, 1.0f));
        
        window->DrawList->AddImage(user_image, icon_pos_min, icon_pos_max, ImVec2(0,0), ImVec2(1,1), icon_tint);
    }

    ImVec4 textUnselected = ImVec4(0.7f, 0.7f, 0.7f, 1.0f);
    ImVec4 textSelected   = ImVec4(1.0f, 1.0f, 1.0f, 1.0f); 
    
    ImGui::PushStyleColor(ImGuiCol_Text, selected ? textSelected : textUnselected);
    
    float text_start_x = bb.Min.x + padding_left + (user_image ? (icon_size + icon_spacing) : 0.0f);

    ImVec2 textPos = ImVec2(
        text_start_x,
        bb.Min.y + (size.y - label_size.y) * 0.5f
    );

    ImGui::RenderText(textPos, label);
    ImGui::PopStyleColor();

    return pressed;
}

inline bool SubTab(const char* label, bool selected, ImVec2 size) {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;

    ImGuiID id = window->GetID(label);

    ImVec2 pos = window->DC.CursorPos;
    ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
    ImGui::ItemSize(size);
    
    if (!ImGui::ItemAdd(bb, id)) return false;

    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

    ImColor bg = hovered ? ImColor(30, 30, 40, 255) : ImColor(25, 25, 35, 255);
    window->DrawList->AddRectFilled(bb.Min, bb.Max, bg, 4.0f);

    ImVec2 textSize = ImGui::CalcTextSize(label);
    ImVec2 textPos = ImVec2(
        bb.Min.x + (size.x - textSize.x) * 0.5f,
        bb.Min.y + (size.y - textSize.y) * 0.5f
    );

    ImColor textColor = selected ? ImColor(255,255,255,255) : ImColor(180,180,180,255);
    window->DrawList->AddText(textPos, textColor, label);

    if (selected) {
        window->DrawList->AddLine(
            ImVec2(bb.Min.x, bb.Max.y - 2),
            ImVec2(bb.Max.x, bb.Max.y - 2),
            ImColor(230, 0, 0, 255),
            3.0f
        );
    }

    return pressed;
}

void menu() {
    
    DrawFloatingMenuButton();
    
    if (!g_isMenuVisible) return;
    
    ApplyHgTheme();

    static int activeTab = 1;
    static int subTab = 0;

    if (init) {
        ImGui::SetNextWindowSize(ImVec2(620, 680), ImGuiCond_Always);
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse;

        if (ImGui::Begin("##MainMenu", &init, flags)) {
            
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
            ImGui::BeginChild("SideMenu", ImVec2(195, 0), true);
            
            ImGui::Dummy(ImVec2(0.0f, 3.0f));
            
            ImGui::PushFont(font2);
            float totalWidth = ImGui::CalcTextSize("FEA").x + ImGui::CalcTextSize("TURES").x;
            float windowWidth = ImGui::GetWindowSize().x;
            ImGui::SetCursorPosX((windowWidth - totalWidth) * 0.5f);
            ImGui::PushStyleColor(ImGuiCol_Text, rgba(245, 0, 0, 255));
            ImGui::Text("FEA");
            ImGui::PopStyleColor();
            ImGui::SameLine(0, 0);
            ImGui::PushStyleColor(ImGuiCol_Text, rgba(245, 245, 245, 255));
            ImGui::Text("TURES");
            ImGui::PopStyleColor();
            ImGui::PopFont();
            
            ImGui::Dummy(ImVec2(0, 1));
            
            DrawHorizontalLine(0, 0, rgba(240, 0, 0, 200));

            ImGui::Dummy(ImVec2(0, 5));
            
            if (KuydumTabButton("Aimbot", aimbot_logo.textureId, activeTab == 1, ImVec2(-1, 50)))
                activeTab = 1;
                
            ImGui::Dummy(ImVec2(0, 0));
            
            if (KuydumTabButton("Visual", visual_logo.textureId, activeTab == 2, ImVec2(-1, 50)))
                activeTab = 2;    
                
            ImGui::Dummy(ImVec2(0, 0));
            
            if (KuydumTabButton("Exploits", bomb_logo.textureId, activeTab == 3, ImVec2(-1, 50)))
                activeTab = 3;    
                
            ImGui::Dummy(ImVec2(0, 0));
            
            if (KuydumTabButton("Logs", logs_logo.textureId, activeTab == 4, ImVec2(-1, 50)))
                activeTab = 4;    

            ImGui::Dummy(ImVec2(0, 0));
            
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
            
            ImGui::SameLine();
            
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
            ImGui::BeginChild("MainContent", ImVec2(0, 0), true);

            if (activeTab == 1) {
                ImGui::Checkbox("Aimbot Collider", &AimbotCollider);
                ImGui::Checkbox("Enable", &AimbotEsp);
                ImGui::Checkbox("Check Firing", &Aimbot);
                ImGui::Checkbox("Check Aiming", &AimVisible);
                
                ImGui::SliderInt("Aim Fov", &Fov, 0, 180);
                
                const char* aimpos[] = {
                    "Cabeça",
                    "Pescoço",
                    "Corpo",
                    "Quadril"
                };
                ImGui::Combo("Position", &aimPosition, aimpos, IM_ARRAYSIZE(aimpos));
            }

            if (activeTab == 2) {
                float subTabWidth = (ImGui::GetContentRegionAvail().x / 2.0f) - 2.0f; 
                
                if (SubTab("ESP", subTab == 0, ImVec2(subTabWidth, 50))) subTab = 0;
                
                ImGui::SameLine();
                
                if (SubTab("CONFIG", subTab == 1, ImVec2(subTabWidth, 50))) subTab = 1;

                ImGui::Dummy(ImVec2(0, 1));

                if (subTab == 0) {
                    ImGui::Dummy(ImVec2(0, 3));
                    
                    ImGui::Checkbox("Enable", &EnableEsp);
                    ImGui::Checkbox("Show Name", &Nick);
                    ImGui::Checkbox("Show Line", &EspLine);
                    ImGui::Checkbox("Show Box", &EspBox);
                    ImGui::Checkbox("Show Distance", &Dist);
                    ImGui::Checkbox("Show Health", &EspVida);
                    //ImGui::Checkbox("Show Fov", &EspCircle);
                }

                if (subTab == 1) {
                    ImGui::ColorEdit4("##LineColor", (float*)&LineCol, ImGuiColorEditFlags_NoInputs);
                    ImGui::SameLine();
                    ImGui::Text("%s", "Line");    
                
                    
                    ImGui::ColorEdit4("##BoxColor", (float*)&BoxCol, ImGuiColorEditFlags_NoInputs);
                    ImGui::SameLine();
                    ImGui::Text("%s", "Box");    
                   
                    ImGui::ColorEdit4("##NameColor", (float*)&NameCol, ImGuiColorEditFlags_NoInputs);
                    ImGui::SameLine();
                    ImGui::Text("%s", "Name");    
                    
                    ImGui::ColorEdit4("##DistColor", (float*)&DistCol, ImGuiColorEditFlags_NoInputs);
                    ImGui::SameLine();
                    ImGui::Text("%s", "Distance");    
           
                    ImGui::Dummy(ImVec2(0, 3));
                    
                    DrawHorizontalLine(0, 0, rgba(245, 245, 245, 35));
                    
                    ImGui::Dummy(ImVec2(0, 3));
                    
                    ImGui::SliderFloat("Line Thickness", &LineScale, 1.0f, 10.0f, "%.1f"); 
                                    
                    ImGui::SliderFloat("Box Thickness", &BoxScale, 1.0f, 10.0f, "%.1f");
                }
            }

            if (activeTab == 3) {
                /*ImGui::Checkbox("Floating Ghost", &GhostIcon);
                ImGui::Checkbox("Floating Speed", &SpeedIcon);
                ImGui::Checkbox("Floating Teleport 8m", &TpIcon);
                ImGui::Checkbox("Up Player", &UpPlayer);*/
            }    
            
            if (activeTab == 4) {
                ImGui::Dummy(ImVec2(0, 3));
                
                ImGui::Text("Creator : @yadavjeesrc");
                ImGui::Text("Credits : YADAVJE");
                ImGui::Text("Group : https://t.me/yadavjeesrc");
            }    
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
        }
        ImGui::End();
    }
}
