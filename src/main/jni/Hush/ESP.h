#pragma once
#include "importz.h"
#include "aimbot.h"
#include <cstdint>   // uintptr_t
#include <algorithm> // std::clamp
#include <string>

ImVec4 LineCol = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 BoxCol  = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 NameCol = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 DistCol = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

int LinePos = 0;
int HealthPos = 0;
int TextStyle = 0;

float LineScale = 1.0f;
float BoxScale = 1.0f;

void DrawESP(float screenWidth, float screenHeight) {
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    if (!draw || !EnableEsp) return;

    void* current_Match = Curent_Match();
    void* local_player = GetLocalPlayer(current_Match);
    if (!local_player || !current_Match) return;

    MyDictionary* players = *(MyDictionary**)((long)current_Match + ListPlayer);
    void* camera = Camera_main();

    if (!players || !players->entries || !camera) return;

    for (int i = 0; i < players->count; ++i) {
        DictionaryEntry entry = players->entries->vector[i];
        if (entry.hashCode < 0) continue;

        void* enemy = entry.value;
        if (!enemy || enemy == local_player) continue;
        if (get_isLocalTeam(enemy)) continue;
        if (!get_isVisible(enemy)) continue;

        Vector3 toePos = getPosition(enemy);
        Vector3 toeScreen = WorldToScreenPoint(camera, toePos);
        if (toeScreen.z < 1) continue;

        Vector3 headPos = toePos + Vector3(0, 1.7f, 0);
        Vector3 headScreen = WorldToScreenPoint(camera, headPos);
        if (headScreen.z < 1) continue;

        float distance = Vector3::Distance(getPosition(local_player), headPos);  
                
        float height = abs(headScreen.y - toeScreen.y) * (1.2f / 1.1f);
        float width = height * 0.5f;
        Rect rect(headScreen.x - width / 2.f, screenHeight - headScreen.y, width, height);

        bool isKnocked = get_IsDieing(enemy);

        ImColor lineColor = isKnocked
            ? ImVec4(1.0f, 0.0f, 0.0f, 1.0f)
            : LineCol;
            
        ImColor BoxColor = isKnocked
            ? ImVec4(1.0f, 0.0f, 0.0f, 1.0f)
            : BoxCol;

        if (EspLine) {
            ImVec2 startPoint;
            ImVec2 hitPoint;

            startPoint = ImVec2(screenWidth * 0.5f, 0.0f);
            hitPoint = ImVec2(rect.x + rect.w * 0.5f, rect.y);

            draw->AddLine(startPoint, hitPoint, lineColor, LineScale);
        }

        if (EspBox) {
            ImVec2 min(rect.x, rect.y);
            ImVec2 max(rect.x + rect.w, rect.y + rect.h);

            draw->AddRect(min, max, BoxColor, 0.0f, 0, BoxScale);
        }
    
        if (Nick) {      
            std::string enemyName = GetNameFromPlayer(enemy);      

            if (enemyName.empty())      
            enemyName = "RJD";      

            if (enemyName.size() > 999)      
                enemyName = enemyName.substr(0, 999) + "...";      

            ImFont* font = ImGui::GetFont();      
            float scaledFontSize = ImGui::GetFontSize() * 0.55f;      

            ImVec2 nameSize = font->CalcTextSizeA(scaledFontSize, 1e9f, 0.0f, enemyName.c_str());      
            ImVec2 headPos(rect.x + rect.w * 0.5f, rect.y);      
            ImVec2 namePos(headPos.x - (nameSize.x * 0.5f), rect.y - nameSize.y - 2.0f);      

            draw->AddText(font, scaledFontSize, namePos, ImGui::GetColorU32(NameCol), enemyName.c_str());
        
            if (TextStyle == 1) {      
                draw->AddRectFilled(ImVec2(namePos.x - 3, namePos.y - 2), ImVec2(namePos.x + nameSize.x + 3, namePos.y + nameSize.y + 2), IM_COL32(0, 0, 0, 120), 2.0f);      
            }      
        }      
        
        if (Dist) {      
            char distanceText[32];      
            sprintf(distanceText, "%.2fm", distance);      

            ImFont* font = ImGui::GetFont();      
            float scaledFontSize = ImGui::GetFontSize() * 0.55;

            ImVec2 distSize = font->CalcTextSizeA(scaledFontSize, 1e9f, 0.0f, distanceText);      
            ImVec2 headPos(rect.x + rect.w * 0.5f, rect.y);      
            ImVec2 distPos(headPos.x - (distSize.x * 0.5f), rect.y + rect.h + 2.0f);      

            draw->AddText(font, scaledFontSize, distPos, ImGui::GetColorU32(DistCol), distanceText);      
            
            if (TextStyle == 1) {      
                draw->AddRectFilled(ImVec2(distPos.x - 3, distPos.y - 2), ImVec2(distPos.x + distSize.x + 3, distPos.y + distSize.y + 2), IM_COL32(0, 0, 0, 120), 2.0f);      
            }      
        }       
        
        if (EspVida) {      
            float maxHealth        = get_MaxHP(enemy);      
            float currentHealth    = GetHp(enemy);      
            float healthPercentage = (maxHealth > 0.0f) ? currentHealth / maxHealth : 0.0f;      
            healthPercentage       = std::clamp(healthPercentage, 0.0f, 1.0f);      

            ImVec4 colorGreen  = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);      
            ImVec4 colorYellow = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);      
            ImVec4 colorRed    = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);      
            ImVec4 healthColor;      

            if (isKnocked) {      
                healthColor = colorRed;      
            } else {      
                if (healthPercentage > 0.5f) {      
                    float t = (healthPercentage - 0.5f) / 0.5f;      
                    healthColor = ImLerp(colorYellow, colorGreen, t);      
                } else {      
                    float t = healthPercentage / 0.5f;      
                    healthColor = ImLerp(colorRed, colorYellow, t);      
                }      
            }      

            float barWidth = 3.5f;      
            float spacing = 1.0f;      

            auto DrawHealthBar = [&](float xOffset) {      
                ImVec2 barPos(xOffset, rect.y);      
                ImVec2 barSize(barWidth, rect.h * healthPercentage);      

                draw->AddRectFilled(ImVec2(barPos.x, barPos.y), ImVec2(barPos.x + barWidth, barPos.y + rect.h), ImColor(40, 40, 40, 150));      
                draw->AddRectFilled(ImVec2(barPos.x, barPos.y + rect.h - barSize.y), ImVec2(barPos.x + barWidth, barPos.y + rect.h), ImColor(healthColor));      
            };      
            
            if (HealthPos == 0) {      
                DrawHealthBar(rect.x - barWidth - spacing);      
            } else if (HealthPos == 1) {      
                DrawHealthBar(rect.x + rect.w + spacing);      
            }      
        }      
    }
    
    if (EspCircle) {
        ImVec2 screenCenter(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y / 2.0f);
        draw->AddCircle(screenCenter, Fov, ImColor(255, 255, 255, 255), 64, 1.0f);
    }
}
