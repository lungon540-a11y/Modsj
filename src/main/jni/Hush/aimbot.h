#pragma once
#include "ESP.h"
#include "pointers.h"
#include <thread>

int Aimtype = 0;
int ChestShotsBeforeHead = 3; // padrão: 3 tiros no peito antes de subir pra cabeça

bool IsVisible(void* closestEnemy) {
	void* Object = static_cast<void*>(nullptr);
	Vector3 Camera = Transform_INTERNAL_GetPosition(Component_GetTransform(Camera_main()));
	Vector3 Collider = Transform_INTERNAL_GetPosition(Component_GetTransform(Player_GetHeadCollider(closestEnemy)));
	if (!Physics_Raycast(Camera, Collider, 12, &Object)) {
		return true;
	}
	else {
		return false;
	}
}

Vector3 GetAdjustedPosition(void* closestEnemy) {
    Vector3 headPos = GetHeadPosition(closestEnemy);
    if (aimPosition == 1) {
        headPos.y += NECK_OFFSET;
    } else if (aimPosition == 2) {
        Vector3 hipPos = GetHipPosition(closestEnemy);
        headPos = Vector3::Lerp(headPos, hipPos, 0.5f);
    } else if (aimPosition == 3) {
        headPos = GetHipPosition(closestEnemy);
    }
    return headPos;
}

Quaternion GetCameraRotation(void* localPlayer) {
    return GetRotation(Component_GetTransform(Camera_main()));
}

bool IsInFov(Vector3 enemyPos, Vector3 playerPos, float fovLimit) {
    float dx = enemyPos.x - playerPos.x;
    float dy = enemyPos.y - playerPos.y;
    float dz = enemyPos.z - playerPos.z;

    float distance = sqrtf(dx * dx + dy * dy + dz * dz);
    if (distance == 0) return false;

    float angle = acosf(dx / distance) * (360.0f / 3.14159f);
    return angle <= fovLimit;
}

void* EnemyVisible(void* match) {
    if (!match || !Startgs) return nullptr;

    float shortestDistance = 99999.0f;
    float maxAngle = Fov;
    void* closestEnemy = nullptr;
    void* LocalPlayer = GetLocalPlayer(match);
    if (!LocalPlayer) return nullptr;

    auto players = *(MyDictionary**)((uintptr_t)match + ListPlayer);
    if (!players || !players->entries) return nullptr;

    auto entries = players->entries;

    for (int u = 0; u < players->count; u++) {
        DictionaryEntry& entry = entries->vector[u];
        if (entry.hashCode < 0) continue;

        void* Player = entry.value;
        if (!Player) continue;
        

        if (!get_isLocalTeam(Player)
            && !get_IsDieing(Player)
            && get_isVisible(Player)
            && get_MaxHP(Player) > 0) {

            Vector3 PlayerPos = GetHeadPosition(Player);
            Vector3 LocalPlayerPos = GetHeadPosition(LocalPlayer);
            Vector3 targetDir = Vector3::Normalized(PlayerPos - LocalPlayerPos);

            float angle = Vector3::Angle(targetDir, GetForward(Component_GetTransform(Camera_main()))) * 100.0f;
            if (!get_God(Player)) {
                if (AimVisible) {
                    if (IsVisible(Player) &&
                        angle <= maxAngle &&
                        angle < shortestDistance) {
                        shortestDistance = angle;
                        closestEnemy = Player;
                    }
                } else {
                    if (angle <= maxAngle &&
                        angle < shortestDistance) {
                        shortestDistance = angle;
                        closestEnemy = Player;
                    }
                }
            }
        }
    }
    return closestEnemy;
}

void Aimbott() {
    if (!AimbotEsp || !Aimbot) return;

    void* CurrentMatch = Curent_Match();
    if (!CurrentMatch) return;  

    void* local_player = GetLocalPlayer(CurrentMatch);
    if (!local_player) return;  

    void* enemyVisible = EnemyVisible(CurrentMatch);
    if (!enemyVisible) return;  

    Vector3 enemyLocation = GetAdjustedPosition(enemyVisible);
    Vector3 playerLocation = CameraMain(local_player);  

    Quaternion currentRotation = GetRotation(Component_GetTransform(Camera_main()));  
    Quaternion targetRotation = GetRotationToLocation(enemyLocation, 0.1f, playerLocation);  

    Quaternion smoothRotation;  
    if (aimSmoothing <= 0) {  
        smoothRotation = targetRotation;  
    } else {  
        float smoothFactor = aimSmoothing / 10.0f;  
        if (smoothFactor < 0.0f) smoothFactor = 0.0f;  
        if (smoothFactor > 1.0f) smoothFactor = 1.0f;  
            smoothRotation = Quaternion::Slerp(currentRotation, targetRotation, smoothFactor);  
    }  

    bool isFiring = get_IsFiring(local_player);  
    if (isFiring) {
        set_aim(local_player, smoothRotation);  
    }
}

bool AimbotCollider = false;
float ColliderFov = 15.0f;

void AimCollider() {
    if (!AimbotEsp || !AimbotCollider) return;
    
    void* current_Match = Curent_Match();
    if (!current_Match) return;
        
    void* local_player = GetLocalPlayer(current_Match);
    if (!local_player) return;    
        
    void* closestEnemy = EnemyVisible(current_Match);
    if (!closestEnemy) return;

    Vector3 enemyLocation = GetAdjustedPosition(closestEnemy);
    Vector3 playerLocation = CameraMain(local_player);
  
    void* currentCollider = *(void**)((uintptr_t)closestEnemy + 0x78);
    void* headCollider = Player_GetHeadCollider(closestEnemy);
    
    if (!headCollider) return;
  
    if (currentCollider != headCollider) {
        static auto lastSwitch = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastSwitch).count();
        
        int minDelay = 50 + (rand() % 100);
        if (elapsed < minDelay) return;
        
        SetAimCollider(closestEnemy, headCollider);
        lastSwitch = now;
    }
}

bool (*orig_NeedSendMessage)(void* _this, int Value);
bool hook_NeedSendMessage(void* _this, int Value) {
    if (_this != nullptr) {
        if (AimbotEsp && GhostHack) {
            return false; 
        }
    }
    return orig_NeedSendMessage(_this, Value);
}
